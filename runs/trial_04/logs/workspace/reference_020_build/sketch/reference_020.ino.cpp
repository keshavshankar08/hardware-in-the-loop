#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_020/reference_020.ino"
#include <Servo.h>
Servo servo1;
int currentPosition = 0;
int increment = 10;
#line 5 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_020/reference_020.ino"
void setup();
#line 9 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_020/reference_020.ino"
void loop();
#line 5 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/reference_020/reference_020.ino"
void setup() {
  servo1.attach(2);  
  servo1.write(currentPosition);  
}
void loop() {
  for (currentPosition = 0; currentPosition <= 180; currentPosition += increment) {
    servo1.write(currentPosition);  
    delay(2000);  
  }
  for (currentPosition = 180; currentPosition >= 0; currentPosition -= increment) {
    servo1.write(currentPosition);  
    delay(2000);  
  }
}

