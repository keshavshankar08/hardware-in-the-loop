#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_012/case_012.ino"
// Define the 7-segment display segments
// Based on the connections to the 74HC595 shift register (sr1)
// Q0 = A, Q1 = B, Q2 = C, Q3 = D, Q4 = E, Q5 = F, Q6 = G, Q7 = DP (not used)
// We will use Q0-Q6 to drive the 7-segment display

// Define the shift register pins
#define DS_PIN  A0  // Data (DS)
#define SHCP_PIN A1 // Shift Clock (SHCP)
#define STCP_PIN A2 // Storage Clock (STCP)

// Define the button pin
#define BTN_PIN 2  // Connected to btn1:1.l

// Counter variables
int count = 0;
int maxCount = 9;

// Debouncing variables
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; // Debounce time in milliseconds

// Segment patterns for digits 0-9 (common anode)
// A = Q0, B = Q1, C = Q2, D = Q3, E = Q4, F = Q5, G = Q6
// 1 = ON, 0 = OFF
int segmentPatterns[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 0, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// Function to shift data to the 74HC595 shift register
#line 39 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_012/case_012.ino"
void shiftOutData(int data);
#line 56 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_012/case_012.ino"
void displayNumber(int number);
#line 70 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_012/case_012.ino"
void setup();
#line 83 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_012/case_012.ino"
void loop();
#line 39 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_012/case_012.ino"
void shiftOutData(int data) {
  // Shift data out to the shift register
  for (int i = 0; i < 8; i++) {
    if (data & 0x01) {
      digitalWrite(DS_PIN, HIGH);
    } else {
      digitalWrite(DS_PIN, LOW);
    }
    data >>= 1;
    digitalWrite(SHCP_PIN, HIGH);
    digitalWrite(SHCP_PIN, LOW);
  }
  digitalWrite(STCP_PIN, HIGH);
  digitalWrite(STCP_PIN, LOW);
}

// Function to display a number on the 7-segment display
void displayNumber(int number) {
  // Clear all segments
  for (int i = 0; i < 7; i++) {
    digitalWrite(i, HIGH); // Set all segments to HIGH (off)
  }

  // Set the segments based on the pattern
  for (int i = 0; i < 7; i++) {
    if (segmentPatterns[number][i]) {
      digitalWrite(i, LOW); // Turn on the segment
    }
  }
}

void setup() {
  // Set the shift register pins as outputs
  pinMode(DS_PIN, OUTPUT);
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);

  // Set the button pin as input with pull-up resistor
  pinMode(BTN_PIN, INPUT_PULLUP);

  // Initialize the 7-segment display to show 0
  displayNumber(0);
}

void loop() {
  // Read the button state
  int buttonState = digitalRead(BTN_PIN);

  // Check if the button is pressed
  if (buttonState == LOW) {
    // Debounce check
    if (millis() - lastDebounceTime > debounceDelay) {
      // Increment the counter
      count += 3;
      if (count > maxCount) {
        count = 0; // Wrap around to 0
      }

      // Update the display
      displayNumber(count);

      // Update the last debounce time
      lastDebounceTime = millis();
    }
  }
}

