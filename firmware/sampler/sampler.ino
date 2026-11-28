// Sampler and stimulus driver for the hardware-in-the-loop harness.
//
// Flash this once onto the probe board. It watches the device under test, drives
// that device's inputs on a schedule, and holds its reset line so every run starts
// from the same place. It never runs the model's code.
//
// Levels are captured with pin-change interrupts rather than polling. Contact
// bounce is 1-10 ms but a glitch can be 100 us, and any polling rate silently
// drops edges below it. Bounce is the one failure the whole argument rests on, so
// it cannot be approximate.
//
// Pulse width and PWM duty are timed from edges instead. Arduino PWM runs near
// 490 Hz, so polling at any rate beats against it and the duty figure wanders;
// timing one high period and one low period gives the ratio exactly. Only one of
// these blocking measurements runs per cycle.
//
// The reset line matters most. Uploading reboots the device, but the host then
// closes that port and talks to this board, so sampling would otherwise begin
// seconds into the device's run and every absolute timestamp would be measured at
// the wrong moment.

#include <Arduino.h>

// An Uno has 2 KB of SRAM in total, so the arrays are sized per board rather than
// generously everywhere. Every string literal below is wrapped in F() for the same
// reason: on AVR an unwrapped literal is copied into SRAM at boot.
#if defined(__AVR_ATmega2560__)
static const uint8_t MAX_CHANNELS = 24;
static const uint8_t MAX_EVENTS = 24;
static const uint8_t RING_SIZE = 128;
static const uint8_t LINE_SIZE = 160;
#else
static const uint8_t MAX_CHANNELS = 8;
static const uint8_t MAX_EVENTS = 8;
static const uint8_t RING_SIZE = 32;
static const uint8_t LINE_SIZE = 96;
#endif

static const unsigned long MEASURE_PERIOD_MS = 200;
static const unsigned long PULSE_TIMEOUT_US = 25000;  // one servo frame plus margin
static const unsigned long DUTY_TIMEOUT_US = 5000;    // ~2.5 PWM periods at 490 Hz
static const unsigned long RESET_HOLD_MS = 20;
static const unsigned long BOOT_SETTLE_MS = 1000;      // bootloader hands over

// Past this many edges a pin is almost certainly being toggled every loop
// iteration, which is what undebounced button code does. Beyond the cap the pin's
// interrupt is switched off at the hardware level, not merely left unreported: an
// LED toggling at 100 kHz raises interrupts faster than they can be serviced, and
// the board would otherwise spend all its time in the handler and never finish the
// run. The count and the shortest gap are reported at the end instead, which
// diagnoses the fault better than thousands of lines would.
static const unsigned int EDGE_REPORT_LIMIT = 200;

enum Role : uint8_t { R_NONE, R_READ, R_PULSE, R_DUTY, R_PRESS, R_ANALOG, R_RESET };

struct Channel {
  uint8_t pin;
  Role role;
  volatile uint8_t* portReg;
  uint8_t bitMask;
  int8_t lastLevel;
  int16_t lastReported;
  unsigned int edgeCount;
  unsigned long lastEdgeUs;
  unsigned long minIntervalUs;
  unsigned long lastMeasureMs;
};

struct Event {
  unsigned long atMs;
  uint8_t pin;
  bool analog;
  unsigned int argument;
  bool fired;
  bool holding;
  unsigned long releaseMs;
};

struct Edge {
  unsigned long atUs;
  uint8_t pin;
  uint8_t level;
};

static Channel channels[MAX_CHANNELS];
static uint8_t channelCount = 0;
static Event events[MAX_EVENTS];
static uint8_t eventCount = 0;
static int8_t resetIndex = -1;
static unsigned long runMs = 0;

static volatile Edge ring[RING_SIZE];
static volatile uint8_t ringHead = 0;
static volatile uint8_t ringTail = 0;

// Interrupt entries during one run. The per-pin edge count cannot be trusted as a
// circuit breaker on its own: when a pin is switching faster than the handler can
// run, the level read is often back where it started, so no change is seen and the
// per-pin counter barely advances while the handler still consumes every cycle.
// Counting entries catches that, because an entry happens whatever the level says.
static volatile unsigned int isrEntries = 0;
static volatile bool floodStopped = false;
static const unsigned int ISR_ENTRY_LIMIT = 2000;

static char line[LINE_SIZE];
static uint8_t lineLength = 0;

static int resolvePin(const char* token) {
  if (token[0] == 'D') return atoi(token + 1);
  if (token[0] == 'A') return A0 + atoi(token + 1);
  return atoi(token);
}

static void printSignal(uint8_t pin) {
  if (pin >= A0) { Serial.print('A'); Serial.print(pin - A0); }
  else { Serial.print('D'); Serial.print(pin); }
}

static Role parseRole(const char* token) {
  if (!strcmp(token, "READ")) return R_READ;
  if (!strcmp(token, "PULSE")) return R_PULSE;
  if (!strcmp(token, "DUTY")) return R_DUTY;
  if (!strcmp(token, "PRESS")) return R_PRESS;
  if (!strcmp(token, "ANALOG")) return R_ANALOG;
  if (!strcmp(token, "RESET")) return R_RESET;
  return R_NONE;
}

// The ISR only timestamps and queues, so it stays short. Every READ channel is
// checked against its own port register rather than by walking one port by offset,
// which is what makes this correct on a Mega as well as an Uno.
static void captureEdges() {
  if (++isrEntries > ISR_ENTRY_LIMIT) {
    // Switch every pin-change interrupt off at the hardware level. Left running,
    // the board would spend the whole run in this handler and never report
    // anything, which looks exactly like a dead sampler.
    PCICR = 0;
    floodStopped = true;
    return;
  }
  unsigned long nowUs = micros();
  for (uint8_t i = 0; i < channelCount; i++) {
    Channel& channel = channels[i];
    if (channel.role != R_READ) continue;
    uint8_t level = (*channel.portReg & channel.bitMask) ? 1 : 0;
    if (level == channel.lastLevel) continue;
    channel.lastLevel = level;

    if (channel.lastEdgeUs) {
      unsigned long gap = nowUs - channel.lastEdgeUs;
      if (!channel.minIntervalUs || gap < channel.minIntervalUs) channel.minIntervalUs = gap;
    }
    channel.lastEdgeUs = nowUs;
    channel.edgeCount++;

    if (channel.edgeCount > EDGE_REPORT_LIMIT) {
      // Stop the flood in hardware so the main loop can run again.
      *digitalPinToPCMSK(channel.pin) &= ~bit(digitalPinToPCMSKbit(channel.pin));
      continue;
    }

    uint8_t next = (ringHead + 1) % RING_SIZE;
    if (next == ringTail) continue;  // host is behind; drop rather than block
    ring[ringHead].atUs = nowUs;
    ring[ringHead].pin = channel.pin;
    ring[ringHead].level = level;
    ringHead = next;
  }
}

ISR(PCINT0_vect) { captureEdges(); }
ISR(PCINT1_vect) { captureEdges(); }
ISR(PCINT2_vect) { captureEdges(); }

static void enablePinChange(uint8_t pin) {
  *digitalPinToPCMSK(pin) |= bit(digitalPinToPCMSKbit(pin));
  PCIFR |= bit(digitalPinToPCICRbit(pin));
  PCICR |= bit(digitalPinToPCICRbit(pin));
}

static void applyRole(Channel& channel) {
  switch (channel.role) {
    case R_READ:
      pinMode(channel.pin, INPUT);
      channel.portReg = portInputRegister(digitalPinToPort(channel.pin));
      channel.bitMask = digitalPinToBitMask(channel.pin);
      channel.lastLevel = digitalRead(channel.pin);
      // Pin-change interrupts are enabled in handleGo, not here. Enabled at CONFIG,
      // a device already toggling its outputs floods this board while the host is
      // still sending STIM/ARM/GO, and the serial bytes are dropped.
      break;
    case R_PULSE:
    case R_DUTY:
      pinMode(channel.pin, INPUT);
      break;
    case R_PRESS:
      // High-impedance when idle so the device's own pull-up holds the line high.
      // Driving it high instead would short through this board if the physical
      // button were ever pressed.
      pinMode(channel.pin, INPUT);
      break;
    case R_ANALOG:
      pinMode(channel.pin, OUTPUT);
      analogWrite(channel.pin, 0);
      break;
    case R_RESET:
      pinMode(channel.pin, INPUT);
      break;
    default:
      break;
  }
}

static void handleConfig(char* arguments) {
  channelCount = 0;
  resetIndex = -1;
  PCICR = 0;
  for (char* token = strtok(arguments, ","); token && channelCount < MAX_CHANNELS;
       token = strtok(NULL, ",")) {
    char* equals = strchr(token, '=');
    if (!equals) continue;
    *equals = '\0';
    Channel& channel = channels[channelCount];
    channel.pin = resolvePin(token);
    channel.role = parseRole(equals + 1);
    channel.portReg = NULL;
    channel.bitMask = 0;
    channel.lastLevel = -1;
    channel.lastReported = -1;
    channel.edgeCount = 0;
    channel.lastEdgeUs = 0;
    channel.minIntervalUs = 0;
    channel.lastMeasureMs = 0;
    if (channel.role == R_NONE) continue;
    applyRole(channel);
    if (channel.role == R_RESET) resetIndex = channelCount;
    channelCount++;
  }
  Serial.print(F("OK CONFIG "));
  Serial.print(channelCount);
  Serial.println(resetIndex >= 0 ? F(" reset") : F(" noreset"));
}

static void handleStim(char* arguments) {
  if (eventCount >= MAX_EVENTS) { Serial.println(F("ERR too many events")); return; }
  char* at = strtok(arguments, " ");
  char* signal = strtok(NULL, " ");
  char* action = strtok(NULL, " ");
  char* value = strtok(NULL, " ");
  if (!at || !signal || !action) { Serial.println(F("ERR malformed STIM")); return; }

  Event& event = events[eventCount++];
  event.atMs = strtoul(at, NULL, 10);
  event.pin = resolvePin(signal);
  event.analog = !strcmp(action, "ANALOG");
  event.argument = value ? atoi(value) : 150;
  event.fired = false;
  event.holding = false;
  event.releaseMs = 0;
  Serial.println(F("OK STIM"));
}

static void handleArm(char* arguments) {
  runMs = strtoul(arguments, NULL, 10);
  for (uint8_t i = 0; i < eventCount; i++) { events[i].fired = false; events[i].holding = false; }
  for (uint8_t i = 0; i < channelCount; i++) {
    channels[i].edgeCount = 0;
    channels[i].lastEdgeUs = 0;
    channels[i].minIntervalUs = 0;
    channels[i].lastMeasureMs = 0;
    channels[i].lastReported = -1;
    if (channels[i].role == R_READ) {
      channels[i].lastLevel = digitalRead(channels[i].pin);
    }
  }
  ringHead = ringTail = 0;
  Serial.println(F("OK ARM"));
}

static bool pulseReset() {
  if (resetIndex < 0) return false;
  uint8_t pin = channels[resetIndex].pin;
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
  delay(RESET_HOLD_MS);
  pinMode(pin, INPUT);  // release rather than drive high
  delay(BOOT_SETTLE_MS);
  return true;
}

static void drainRing(unsigned long startUs) {
  while (ringTail != ringHead) {
    Edge edge = { ring[ringTail].atUs, ring[ringTail].pin, ring[ringTail].level };
    ringTail = (ringTail + 1) % RING_SIZE;

    // Edges captured while the device was still booting predate the clock, and
    // subtracting a later start from them wraps an unsigned 32-bit microsecond
    // count around to roughly 4295 seconds.
    if ((long)(edge.atUs - startUs) < 0) continue;

    Serial.print(F("T "));
    Serial.print(edge.atUs - startUs);
    Serial.print(' ');
    printSignal(edge.pin);
    Serial.print('=');
    Serial.println(edge.level);
  }
}

static int measureDuty(uint8_t pin) {
  unsigned long high = pulseIn(pin, HIGH, DUTY_TIMEOUT_US);
  unsigned long low = pulseIn(pin, LOW, DUTY_TIMEOUT_US);
  // A pin held steadily on or off has no edges to time, so its level answers.
  if (!high && !low) return digitalRead(pin) == HIGH ? 255 : 0;
  if (!high) return 0;
  if (!low) return 255;
  return (int)((high * 255UL) / (high + low));
}

static void serviceEvents(unsigned long elapsedMs) {
  for (uint8_t i = 0; i < eventCount; i++) {
    Event& event = events[i];
    if (!event.fired && elapsedMs >= event.atMs) {
      event.fired = true;
      if (event.analog) {
        analogWrite(event.pin, map(event.argument, 0, 1023, 0, 255));
      } else {
        pinMode(event.pin, OUTPUT);
        digitalWrite(event.pin, LOW);
        event.releaseMs = elapsedMs + event.argument;
        event.holding = true;
      }
      Serial.print(F("E "));
      Serial.print(elapsedMs);
      Serial.print(' ');
      printSignal(event.pin);
      Serial.println(event.analog ? F(" ANALOG") : F(" PRESS"));
    }
    if (event.holding && elapsedMs >= event.releaseMs) {
      pinMode(event.pin, INPUT);  // release back to the device's pull-up
      event.holding = false;
    }
  }
}

static void measureOne(unsigned long elapsedMs) {
  for (uint8_t i = 0; i < channelCount; i++) {
    Channel& channel = channels[i];
    if (channel.role != R_PULSE && channel.role != R_DUTY) continue;
    if (elapsedMs - channel.lastMeasureMs < MEASURE_PERIOD_MS) continue;
    channel.lastMeasureMs = elapsedMs;

    if (channel.role == R_PULSE) {
      unsigned long high = pulseIn(channel.pin, HIGH, PULSE_TIMEOUT_US);
      unsigned long low = high ? pulseIn(channel.pin, LOW, PULSE_TIMEOUT_US) : 0;
      Serial.print(F("P "));
      Serial.print(elapsedMs);
      Serial.print(' ');
      printSignal(channel.pin);
      Serial.print(F(" pulse="));
      Serial.print(high);
      Serial.print(F(" period="));
      Serial.println(high + low);
    } else {
      int duty = measureDuty(channel.pin);
      if (channel.lastReported < 0 || abs(duty - channel.lastReported) > 4) {
        channel.lastReported = duty;
        Serial.print(F("D "));
        Serial.print(elapsedMs);
        Serial.print(' ');
        printSignal(channel.pin);
        Serial.print(F(" duty="));
        Serial.println(duty);
      }
    }
    return;  // one blocking measurement per cycle
  }
}

static void handleGo() {
  bool wasReset = pulseReset();

  // The device toggles its pins as it boots. Those edges belong to the bootloader
  // rather than the sketch, and they predate the clock, so the queue is emptied and
  // levels re-read after the reset settles and just before timing starts.
  noInterrupts();
  ringHead = 0;
  ringTail = 0;
  isrEntries = 0;
  floodStopped = false;
  // Start watching pins only now, after every command has been received. Masks
  // left over from earlier runs are cleared so only this run's READ pins fire.
  PCICR = 0;
  PCMSK0 = 0;
  PCMSK1 = 0;
  PCMSK2 = 0;
  for (uint8_t i = 0; i < channelCount; i++) {
    Channel& channel = channels[i];
    if (channel.role != R_READ) continue;
    channel.lastLevel = (*channel.portReg & channel.bitMask) ? 1 : 0;
    channel.edgeCount = 0;
    channel.lastEdgeUs = 0;
    channel.minIntervalUs = 0;
    enablePinChange(channel.pin);
  }
  interrupts();

  Serial.print(F("START "));
  Serial.println(wasReset ? F("reset") : F("noreset"));

  unsigned long runStartMs = millis();
  unsigned long runStartUs = micros();

  // Report where every pin starts. Interrupts only fire on change, so a pin that
  // begins high and stays high until the first press would otherwise leave no
  // record at all, and any check before that press would find nothing.
  for (uint8_t i = 0; i < channelCount; i++) {
    Channel& channel = channels[i];
    if (channel.role == R_READ) {
      Serial.print(F("T 0 "));
      printSignal(channel.pin);
      Serial.print('=');
      Serial.println((*channel.portReg & channel.bitMask) ? 1 : 0);
    } else if (channel.role == R_DUTY) {
      channel.lastReported = measureDuty(channel.pin);
      Serial.print(F("D 0 "));
      printSignal(channel.pin);
      Serial.print(F(" duty="));
      Serial.println(channel.lastReported);
    } else if (channel.role == R_PULSE) {
      unsigned long high = pulseIn(channel.pin, HIGH, PULSE_TIMEOUT_US);
      unsigned long low = high ? pulseIn(channel.pin, LOW, PULSE_TIMEOUT_US) : 0;
      Serial.print(F("P 0 "));
      printSignal(channel.pin);
      Serial.print(F(" pulse="));
      Serial.print(high);
      Serial.print(F(" period="));
      Serial.println(high + low);
    }
  }

  unsigned long lastBeatMs = 0;
  while (true) {
    unsigned long elapsedMs = millis() - runStartMs;
    if (elapsedMs >= runMs) break;
    // One beat a second, so a run that stops early says where it stopped.
    if (elapsedMs - lastBeatMs >= 1000) {
      lastBeatMs = elapsedMs;
      Serial.print(F("H "));
      Serial.println(elapsedMs);
    }
    drainRing(runStartUs);
    serviceEvents(elapsedMs);
    measureOne(elapsedMs);
  }
  drainRing(runStartUs);

  for (uint8_t i = 0; i < channelCount; i++) {
    Channel& channel = channels[i];
    if (channel.role == R_ANALOG) analogWrite(channel.pin, 0);
    if (channel.role == R_PRESS) pinMode(channel.pin, INPUT);
    if (channel.role == R_READ &&
        (channel.edgeCount > EDGE_REPORT_LIMIT || floodStopped)) {
      Serial.print(F("S "));
      printSignal(channel.pin);
      Serial.print(F(" edges="));
      Serial.print(channel.edgeCount);
      Serial.print(F(" min_interval_us="));
      Serial.print(channel.minIntervalUs);
      Serial.print(F(" entries="));
      Serial.println(isrEntries);
    }
  }
  Serial.print(F("DONE "));
  Serial.println(runMs);
}

static void dispatch(char* text) {
  char* command = strtok(text, " ");
  if (!command) return;
  char* arguments = strtok(NULL, "");

  if (!strcmp(command, "CONFIG") && arguments) handleConfig(arguments);
  else if (!strcmp(command, "STIM") && arguments) handleStim(arguments);
  else if (!strcmp(command, "ARM") && arguments) handleArm(arguments);
  else if (!strcmp(command, "GO")) handleGo();
  else if (!strcmp(command, "CLEAR")) {
    channelCount = 0; eventCount = 0; resetIndex = -1; PCICR = 0;
    Serial.println(F("OK CLEAR"));
  }
  else if (!strcmp(command, "PING")) Serial.println(F("OK PONG"));
  else { Serial.print(F("ERR unknown ")); Serial.println(command); }
}

void setup() {
  Serial.begin(500000);
  while (!Serial) { ; }
  Serial.println(F("READY sampler"));
}

void loop() {
  while (Serial.available() > 0) {
    char incoming = (char)Serial.read();
    if (incoming == '\n' || incoming == '\r') {
      if (lineLength) { line[lineLength] = '\0'; dispatch(line); lineLength = 0; }
    } else if (lineLength < sizeof(line) - 1) {
      line[lineLength++] = incoming;
    }
  }
}
