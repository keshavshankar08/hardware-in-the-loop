#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_008/reference_008.ino"
int evenPins[] = {3, 5, 7, 9, 11};
int oddPins[] = {2, 4, 6, 8, 10};
#line 3 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_008/reference_008.ino"
void setup();
#line 9 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_008/reference_008.ino"
void loop();
#line 3 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_008/reference_008.ino"
void setup() {
  for(int i = 0; i < 5; i++) {
    pinMode(evenPins[i], OUTPUT);
    pinMode(oddPins[i], OUTPUT);
  }
}
void loop() {
  for(int i = 0; i < 5; i++) {
    digitalWrite(evenPins[i], HIGH);
  }
  delay(2000); 
  for(int i = 0; i < 5; i++) {
    digitalWrite(evenPins[i], LOW);
    digitalWrite(oddPins[i], HIGH);
  }
  delay(2000); 
  for(int i = 0; i < 5; i++) {
    digitalWrite(oddPins[i], LOW);
  }
}

