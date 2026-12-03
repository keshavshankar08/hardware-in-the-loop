#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
#include <Servo.h>

// Define pins for 7-segment display using 74HC595
#define SHCP_PIN 2
#define STCP_PIN 3
#define DS_PIN 4
#define OE_PIN 5
#define MR_PIN 6

// Define LED pins
#define LED1_PIN 7
#define LED2_PIN 8

// Define servo pins
#define SERVO1_PIN 4
#define SERVO2_PIN 5

// Create servo objects
Servo servo1;
Servo servo2;

// Variables for LED blinking
unsigned long ledBlinkTime = 0;
bool led1State = false;

// Variables for 7-segment display
unsigned long segmentUpdateTime = 0;
int segmentValue = 0;

// Variables for servo motors
unsigned long servoUpdateTime = 0;
int servo1Position = 0;
int servo2Position = 180;
bool servo1Direction = true;
bool servo2Direction = false;
bool servo1AtEnd = false;
bool servo2AtEnd = false;

// 7-segment display patterns (common anode)
const byte segmentPatterns[10] = {
  B11111111, // 0
  B01101101, // 1
  B11011011, // 2
  B11110011, // 3
  B01100111, // 4
  B10110111, // 5
  B10111111, // 6
  B11100111, // 7
  B11111111, // 8
  B11101101  // 9
};

// Function to update 7-segment display
#line 54 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void updateSegmentDisplay(int value);
#line 62 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void setSegmentValue(int value);
#line 67 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void blinkLEDs();
#line 77 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void moveServo1();
#line 99 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void moveServo2();
#line 121 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void handleServoMovement();
#line 148 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void setup();
#line 174 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void loop();
#line 54 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_103/case_103.ino"
void updateSegmentDisplay(int value) {
  byte pattern = segmentPatterns[value];
  digitalWrite(OE_PIN, HIGH); // Enable output
  shiftOut(DS_PIN, SHCP_PIN, MSBFIRST, pattern);
  digitalWrite(OE_PIN, LOW); // Disable output
}

// Function to set the 7-segment display to a specific value
void setSegmentValue(int value) {
  updateSegmentDisplay(value);
}

// Function to blink LEDs
void blinkLEDs() {
  if (millis() - ledBlinkTime >= 2000) {
    ledBlinkTime = millis();
    led1State = !led1State;
    digitalWrite(LED1_PIN, led1State);
    digitalWrite(LED2_PIN, !led1State);
  }
}

// Function to move servo1
void moveServo1() {
  if (servo1Direction) {
    if (servo1Position < 180) {
      servo1Position += 1;
    } else {
      servo1Position = 180;
      servo1Direction = false;
      servo1AtEnd = true;
    }
  } else {
    if (servo1Position > 0) {
      servo1Position -= 1;
    } else {
      servo1Position = 0;
      servo1Direction = true;
      servo1AtEnd = true;
    }
  }
  servo1.write(servo1Position);
}

// Function to move servo2
void moveServo2() {
  if (servo2Direction) {
    if (servo2Position > 0) {
      servo2Position -= 1;
    } else {
      servo2Position = 0;
      servo2Direction = false;
      servo2AtEnd = true;
    }
  } else {
    if (servo2Position < 180) {
      servo2Position += 1;
    } else {
      servo2Position = 180;
      servo2Direction = true;
      servo2AtEnd = true;
    }
  }
  servo2.write(servo2Position);
}

// Function to handle servo movement with stop at ends
void handleServoMovement() {
  if (servo1AtEnd) {
    if (servo1Position == 180) {
      delay(2000);
      servo1Position = 180;
      servo1Direction = false;
    } else if (servo1Position == 0) {
      delay(2000);
      servo1Position = 0;
      servo1Direction = true;
    }
    servo1AtEnd = false;
  }
  if (servo2AtEnd) {
    if (servo2Position == 180) {
      delay(2000);
      servo2Position = 180;
      servo2Direction = false;
    } else if (servo2Position == 0) {
      delay(2000);
      servo2Position = 0;
      servo2Direction = true;
    }
    servo2AtEnd = false;
  }
}

void setup() {
  // Set LED pins as output
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);

  // Set 7-segment display pins
  pinMode(DS_PIN, OUTPUT);
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);
  pinMode(OE_PIN, OUTPUT);
  pinMode(MR_PIN, OUTPUT);
  digitalWrite(MR_PIN, HIGH); // MR pin high to enable

  // Set servo pins
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);

  // Initialize LED blinking
  ledBlinkTime = millis();

  // Initialize 7-segment display
  segmentUpdateTime = millis();
}

void loop() {
  // Blink LEDs
  blinkLEDs();

  // Update 7-segment display
  if (millis() - segmentUpdateTime >= 2000) {
    segmentUpdateTime = millis();
    segmentValue = (segmentValue + 1) % 10;
    setSegmentValue(segmentValue);
  }

  // Move servo1
  moveServo1();

  // Move servo2
  moveServo2();

  // Handle servo movement with stop at ends
  handleServoMovement();
}

