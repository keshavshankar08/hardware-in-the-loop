#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_010/reference_010.ino"
#include <Arduino.h>
const int potPin = A3;        
const int btnPin = 12;        
const int ledPins[] = {11, 10, 9, 8, 7, 6, 5, 4, 3, 2}; 
int mappedValue = 0;          
bool buttonPressed = false;   
int previousButtonState = HIGH;
#line 8 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_010/reference_010.ino"
void setup();
#line 14 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_010/reference_010.ino"
void loop();
#line 8 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_010/reference_010.ino"
void setup() {
  pinMode(btnPin, INPUT_PULLUP);
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}
void loop() {
  int potValue = analogRead(potPin);
  mappedValue = map(potValue, 0, 1023, 0, 10);
  if (mappedValue > 10) mappedValue = 10;
  int currentButtonState = digitalRead(btnPin);
  if (currentButtonState != previousButtonState) {
    currentButtonState = digitalRead(btnPin);
    if (currentButtonState != previousButtonState) {
      buttonPressed = !buttonPressed;
    }
    delay(200); 
  }
  int ledIndex;
  if (buttonPressed) {
    ledIndex = 10 - mappedValue;
  } else {
    ledIndex = mappedValue;
  }
  for (int i = 0; i < 10; i++) {
    if (i < ledIndex) {
      if (buttonPressed) {
        digitalWrite(ledPins[i], LOW); 
      }
      else{
        digitalWrite(ledPins[i], HIGH); 
      }
    } else {
      if (buttonPressed) {
        digitalWrite(ledPins[i], HIGH); 
      }
      else{
        digitalWrite(ledPins[i], LOW); 
      }
    }
  }
  delay(100);
}

