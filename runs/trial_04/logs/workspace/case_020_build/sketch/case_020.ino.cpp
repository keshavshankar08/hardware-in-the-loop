#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_020/case_020.ino"
#include <Servo.h>

// Create a Servo object
Servo servo1;

// Define the positions from 0° to 180° in increments of 10°
int positions[] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160, 170, 180};

// Index to track the current position
int index = 0;

#line 12 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_020/case_020.ino"
void setup();
#line 17 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_020/case_020.ino"
void loop();
#line 12 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_020/case_020.ino"
void setup() {
  // Attach the servo to the PWM pin (pin 2)
  servo1.attach(2);
}

void loop() {
  // Move from 0° to 180° in increments of 10°
  for (int i = 0; i < 18; i++) {
    servo1.write(positions[i]);
    delay(2000); // Hold each position for 2 seconds
  }

  // Move from 180° to 0° in decrements of 10°
  for (int i = 17; i >= 0; i--) {
    servo1.write(positions[i]);
    delay(2000); // Hold each position for 2 seconds
  }
}

