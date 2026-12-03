#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_001/reference_001.ino"
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_001/reference_001.ino"
void setup();
#line 5 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_001/reference_001.ino"
void loop();
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_001/reference_001.ino"
void setup() {
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
}
void loop() {
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  delay(5000);
  digitalWrite(2, HIGH);
  delay(5000);
  digitalWrite(3, HIGH);
  delay(5000);
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  delay(5000);
}

