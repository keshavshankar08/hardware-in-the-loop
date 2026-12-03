#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_005/reference_005.ino"
const int buttonPin = 2;    
const int ledPin = 3;        
int buttonState;            
int lastButtonState = HIGH; 
int ledState = HIGH;         
unsigned long lastDebounceTime = 0;  
unsigned long debounceDelay = 50;    
#line 8 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_005/reference_005.ino"
void setup();
#line 13 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_005/reference_005.ino"
void loop();
#line 8 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_005/reference_005.ino"
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);  
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);
}
void loop() {
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {
        ledState = !ledState;  
        digitalWrite(ledPin, ledState);
      }
    }
  }
  lastButtonState = reading;
}

