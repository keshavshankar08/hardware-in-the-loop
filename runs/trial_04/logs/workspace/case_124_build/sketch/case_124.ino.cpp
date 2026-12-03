#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_124/case_124.ino"
// Define the 7-segment display segments
// Based on the connections to the shift register (Q0-Q7)
// Q0 -> A, Q1 -> B, Q2 -> C, Q3 -> D, Q4 -> E, Q5 -> F, Q6 -> G, Q7 -> DP
// We are using only the segments A-G for a single-digit display

// Define the 7-segment display digit patterns (common anode)
// Each pattern is a byte where a 1 represents a segment that should be ON
// (since it's a common anode display, segments are turned ON by connecting to GND)
const byte digitPatterns[10] = {
  B00111111, // 0: A, B, C, D, E, F
  B00000110, // 1: B, C
  B01011011, // 2: A, B, G, E, D
  B01001011, // 3: A, B, G, C, D
  B00100011, // 4: F, G, B, C
  B00110011, // 5: A, F, G, C, D
  B01100011, // 6: A, F, G, C, D, E
  B00000011, // 7: A, B, C
  B01111111, // 8: All segments
  B00000111   // 9: A, B, C, D, F
};

// Define the shift register pins
#define SR_DATA  A0    // DS
#define SR_CLOCK A1    // SHCP
#define SR_LATCH A2    // STCP

// Define the button pins
#define BTN1_PIN 3     // Connected to btn1:1.l
#define BTN2_PIN 4     // Connected to btn2:1.l

// Define the LED pin (connected to mega:2)
#define LED_PIN 2

// Variables
int currentNumber = 0;
bool ledState = false;

// Debouncing variables
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long debounceDelay = 150; // Debounce delay in milliseconds

// Function to update the 7-segment display
#line 44 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_124/case_124.ino"
void updateDisplay(int number);
#line 54 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_124/case_124.ino"
void updateLED(int number);
#line 62 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_124/case_124.ino"
void setup();
#line 80 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_124/case_124.ino"
void loop();
#line 44 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_124/case_124.ino"
void updateDisplay(int number) {
  byte pattern = digitPatterns[number];
  // Shift the pattern to the shift register
  shiftOut(SR_DATA, SR_CLOCK, MSBFIRST, pattern);
  // Latch the data to the display
  digitalWrite(SR_LATCH, HIGH);
  digitalWrite(SR_LATCH, LOW);
}

// Function to update the LED state
void updateLED(int number) {
  if (number % 2 == 0) {
    digitalWrite(LED_PIN, HIGH); // Even number, LED on
  } else {
    digitalWrite(LED_PIN, LOW);  // Odd number, LED off
  }
}

void setup() {
  // Set the shift register pins as outputs
  pinMode(SR_DATA, OUTPUT);
  pinMode(SR_CLOCK, OUTPUT);
  pinMode(SR_LATCH, OUTPUT);
  
  // Set the button pins as inputs with pull-up resistors
  pinMode(BTN1_PIN, INPUT_PULLUP);
  pinMode(BTN2_PIN, INPUT_PULLUP);
  
  // Set the LED pin as output
  pinMode(LED_PIN, OUTPUT);
  
  // Initialize the display to 0 and LED off
  updateDisplay(0);
  updateLED(0);
}

void loop() {
  // Check for button presses with debouncing
  int btn1State = digitalRead(BTN1_PIN);
  int btn2State = digitalRead(BTN2_PIN);

  // Button 1 (increment)
  if (btn1State == LOW) {
    if (millis() - lastDebounceTime1 > debounceDelay) {
      lastDebounceTime1 = millis();
      currentNumber = (currentNumber + 1) % 10;
      updateDisplay(currentNumber);
      updateLED(currentNumber);
    }
  }

  // Button 2 (decrement)
  if (btn2State == LOW) {
    if (millis() - lastDebounceTime2 > debounceDelay) {
      lastDebounceTime2 = millis();
      currentNumber = (currentNumber - 1 + 10) % 10; // Wrap around from 0 to 9
      updateDisplay(currentNumber);
      updateLED(currentNumber);
    }
  }
}

