#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_005/case_005.ino"
// Arduino Mega Code to Toggle LED with Pushbutton

// Define pin connections based on the provided schematic
const int buttonPin = 2;  // Connected to k1:1.l
const int ledPin = 3;     // Connected to led1:A

// State variables
bool ledState = true;     // LED starts in ON state
bool buttonPressed = false;

#line 11 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_005/case_005.ino"
void setup();
#line 22 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_005/case_005.ino"
void loop();
#line 11 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_005/case_005.ino"
void setup() {
  // Initialize LED pin as an output
  pinMode(ledPin, OUTPUT);
  
  // Initialize button pin as an input with internal pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Set initial LED state
  digitalWrite(ledPin, ledState ? HIGH : LOW);
}

void loop() {
  // Read the button state
  bool buttonState = digitalRead(buttonPin);
  
  // Debounce logic: check if the button is pressed and the state has changed
  if (buttonState == LOW && !buttonPressed) {
    // Button is pressed, toggle LED state
    ledState = !ledState;
    digitalWrite(ledPin, ledState ? HIGH : LOW);
    buttonPressed = true;  // Set flag to prevent multiple toggles
  } else if (buttonState == HIGH && buttonPressed) {
    // Button is released, reset the flag
    buttonPressed = false;
  }
}

