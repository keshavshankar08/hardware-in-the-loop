#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_010/case_010.ino"
// Define LED pins based on the connections
// From the connections:
// 'mega:11' -> bargraph1:A1
// 'mega:10' -> bargraph1:A2
// 'mega:9' -> bargraph1:A3
// 'mega:8' -> bargraph1:A4
// 'mega:7' -> bargraph1:A5
// 'mega:6' -> bargraph1:A6
// 'mega:5' -> bargraph1:A7
// 'mega:4' -> bargraph1:A8
// 'mega:3' -> bargraph1:A9
// 'mega:2' -> bargraph1:A10

const int ledPins[] = {11, 10, 9, 8, 7, 6, 5, 4, 3, 2};  // A1 to A10

// Define potentiometer and button pins
const int potPin = A3;          // Analog pin for potentiometer
const int buttonPin = 12;       // Digital pin for button

// Variables
int potValue = 0;
int numLEDs = 0;
int direction = 1;  // 1 for forward (A1 to A10), -1 for reverse (A10 to A1)
bool buttonPressed = false;

#line 26 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_010/case_010.ino"
void setup();
#line 41 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_010/case_010.ino"
void loop();
#line 26 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_010/case_010.ino"
void setup() {
  // Set button pin as input with pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);

  // Set LED pins as output
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  // Initialize LED bar graph to off
  for (int i = 0; i < 10; i++) {
    digitalWrite(ledPins[i], HIGH);  // Turn off all LEDs
  }
}

void loop() {
  // Read potentiometer value
  potValue = analogRead(potPin);

  // Calculate number of LEDs to light based on potentiometer value
  numLEDs = map(potValue, 0, 1023, 0, 10);
  numLEDs = constrain(numLEDs, 0, 10);

  // Update LED bar graph based on direction
  if (direction == 1) {
    // Forward direction: LEDs light from A1 to A10
    for (int i = 0; i < 10; i++) {
      if (i < numLEDs) {
        digitalWrite(ledPins[i], LOW);  // Turn on LED
      } else {
        digitalWrite(ledPins[i], HIGH); // Turn off LED
      }
    }
  } else {
    // Reverse direction: LEDs light from A10 to A1
    for (int i = 0; i < 10; i++) {
      if (i < (10 - numLEDs)) {
        digitalWrite(ledPins[i], HIGH); // Turn off LED
      } else {
        digitalWrite(ledPins[i], LOW);  // Turn on LED
      }
    }
  }

  // Read button state
  if (digitalRead(buttonPin) == LOW) {
    // Button pressed
    if (!buttonPressed) {
      // Toggle direction
      direction *= -1;
      buttonPressed = true;
    }
  } else {
    buttonPressed = false;
  }

  // Delay to avoid rapid changes
  delay(10);
}

