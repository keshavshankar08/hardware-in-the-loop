#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_124/reference_124.ino"
const int SHCP_PIN = A2;  
const int STCP_PIN = A1;  
const int DS_PIN = A0;    
const int BUTTON1_PIN = 3;  
const int BUTTON2_PIN = 4;  
const int LED_PIN = 2;      
const byte segmentCodes[] = {
  0b11000000, 
  0b11111001, 
  0b10100100, 
  0b10110000, 
  0b10011001, 
  0b10010010, 
  0b10000010, 
  0b11111000, 
  0b10000000, 
  0b10010000, 
};
int currentNumber = 0;
bool lastButton1State = HIGH;
bool lastButton2State = HIGH;
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
const unsigned long debounceDelay = 150; 
bool lastStableButton1State = HIGH;
bool lastStableButton2State = HIGH;
#line 27 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_124/reference_124.ino"
void setup();
#line 37 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_124/reference_124.ino"
void loop();
#line 65 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_124/reference_124.ino"
void displayNumber(int number);
#line 71 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_124/reference_124.ino"
void updateLED();
#line 27 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_124/reference_124.ino"
void setup() {
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);
  pinMode(DS_PIN, OUTPUT);
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  displayNumber(currentNumber);
  updateLED();
}
void loop() {
  bool button1State = digitalRead(BUTTON1_PIN);
  if (button1State != lastButton1State) {
    lastDebounceTime1 = millis(); 
  }
  if ((millis() - lastDebounceTime1) > debounceDelay) {
    if (button1State == LOW && lastStableButton1State == HIGH) {
      currentNumber = (currentNumber + 1) % 10; 
      displayNumber(currentNumber);
      updateLED();
    }
    lastStableButton1State = button1State;
  }
  lastButton1State = button1State; 
  bool button2State = digitalRead(BUTTON2_PIN);
  if (button2State != lastButton2State) {
    lastDebounceTime2 = millis();
  }
  if ((millis() - lastDebounceTime2) > debounceDelay) {
    if (button2State == LOW && lastStableButton2State == HIGH) {
      currentNumber = (currentNumber - 1 + 10) % 10; 
      displayNumber(currentNumber);
      updateLED();
    }
    lastStableButton2State = button2State;
  }
  lastButton2State = button2State; 
}
void displayNumber(int number) {
  byte code = segmentCodes[number];
  shiftOut(DS_PIN, SHCP_PIN, MSBFIRST, code);
  digitalWrite(STCP_PIN, HIGH);
  digitalWrite(STCP_PIN, LOW);
}
void updateLED() {
  if (currentNumber % 2 == 0) {
    digitalWrite(LED_PIN, HIGH); 
  } else {
    digitalWrite(LED_PIN, LOW);  
  }
}

