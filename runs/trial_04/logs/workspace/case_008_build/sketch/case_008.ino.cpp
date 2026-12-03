#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_008/case_008.ino"
// LED Bar Graph Alternating Even and Odd Positions
// Arduino Mega Code

// Define pins for the LED bar graph
// Anode (A1 to A10) connected to digital pins 2 to 11
// Cathode (C1 to C10) connected to GND.1 (ground)

// Initialize LED pins
int ledPins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

#line 11 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_008/case_008.ino"
void setup();
#line 19 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_008/case_008.ino"
void loop();
#line 11 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_008/case_008.ino"
void setup() {
  // Initialize all LED pins as outputs
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH); // Turn off LEDs initially
  }
}

void loop() {
  // Initialize: All even positions (A2, A4, A6, A8, A10) lit
  // Even positions correspond to digital pins 2, 4, 6, 8, 10 (indices 0, 2, 4, 6, 8)
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) { // Even positions (indices 0, 2, 4, 6, 8)
      digitalWrite(ledPins[i], LOW); // Turn on even positions
    } else {
      digitalWrite(ledPins[i], HIGH); // Turn off odd positions
    }
  }
  delay(2000); // Wait for 2 seconds

  // Turn off even positions and turn on odd positions
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) { // Even positions (indices 0, 2, 4, 6, 8)
      digitalWrite(ledPins[i], HIGH); // Turn off even positions
    } else {
      digitalWrite(ledPins[i], LOW); // Turn on odd positions
    }
  }
  delay(2000); // Wait for 2 seconds
}

