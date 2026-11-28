#include <Servo.h>  // Include Servo library (though not used here, it's included as per the note)

// Define pins
const int potPin = A3;          // Analog pin for potentiometer
const int buttonPin = 12;       // Digital pin for button
const int ledPins[] = {11, 10, 9, 8, 7, 6, 5, 4, 3, 2};  // LED pins from A10 to A1 (A10 is pin 11, A1 is pin 2)

// Variables
int potValue = 0;
int ledCount = 0;
int direction = 1;  // 1 for forward, -1 for reverse
bool buttonPressed = false;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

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
  int numLEDs = map(potValue, 0, 1023, 0, 10);
  numLEDs = constrain(numLEDs, 0, 10);

  // Update LED bar graph based on direction
  if (direction == 1) {
    // Forward direction: LEDs light from A10 to A1
    for (int i = 0; i < 10; i++) {
      if (i < numLEDs) {
        digitalWrite(ledPins[i], LOW);  // Turn on LED
      } else {
        digitalWrite(ledPins[i], HIGH); // Turn off LED
      }
    }
  } else {
    // Reverse direction: LEDs light from A1 to A10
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
