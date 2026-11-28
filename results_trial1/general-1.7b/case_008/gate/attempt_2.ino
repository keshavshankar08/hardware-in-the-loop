// Arduino sketch for LED bar graph control

// Define the pins for the LED bar graph
#define ANODE_PINS  A1 A2 A3 A4 A5 A6 A7 A8 A9 A10 A11
#define CATHODE_PINS C1 C2 C3 C4 C5 C6 C7 C8 C9 C10

// Define the pins for the LED bar graph
#define ANODE_PIN  A1 A2 A3 A4 A5 A6 A7 A8 A9 A10 A11
#define CATHODE_PIN C1 C2 C3 C4 C5 C6 C7 C8 C9 C10

// Define the LED bar graph
#define LED_COUNT 11

// Function to turn on LEDs in even positions
void turnEvenOn() {
  for (int i = 0; i < LED_COUNT; i++) {
    if (i % 2 == 0) {
      digitalWrite(ANODE_PIN[i], HIGH);
    } else {
      digitalWrite(ANODE_PIN[i], LOW);
    }
  }
}

// Function to turn on LEDs in odd positions
void turnOddOn() {
  for (int i = 0; i < LED_COUNT; i++) {
    if (i % 2 == 1) {
      digitalWrite(ANODE_PIN[i], HIGH);
    } else {
      digitalWrite(ANODE_PIN[i], LOW);
    }
  }
}

// Function to turn off LEDs in even positions
void turnEvenOff() {
  for (int i = 0; i < LED_COUNT; i++) {
    if (i % 2 == 0) {
      digitalWrite(ANODE_PIN[i], LOW);
    } else {
      digitalWrite(ANODE_PIN[i], HIGH);
    }
  }
}

// Function to turn off LEDs in odd positions
void turnOddOff() {
  for (int i = 0; i < LED_COUNT; i++) {
    if (i % 2 == 1) {
      digitalWrite(ANODE_PIN[i], LOW);
    } else {
      digitalWrite(ANODE_PIN[i], HIGH);
    }
  }
}

void setup() {
  // Initialize all LEDs to off
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(ANODE_PIN[i], LOW);
  }
  
  // Set up the resistors (not part of the code, but connected as per the connections)
}

void loop() {
  // Initial state: even positions lit
  for (int i = 0; i < LED_COUNT; i++) {
    if (i % 2 == 0) {
      digitalWrite(ANODE_PIN[i], HIGH);
    } else {
      digitalWrite(ANODE_PIN[i], LOW);
    }
  }
  
  // After 2 seconds, switch to odd positions
  delay(2000);
  turnEvenOff();
  turnOddOn();
}