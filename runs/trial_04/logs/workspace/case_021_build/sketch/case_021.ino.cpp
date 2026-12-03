#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_021/case_021.ino"
#include <Servo.h>

// Create servo objects
Servo servo1;
Servo servo2;
Servo servo3;

// Define the sequence of angles for each servo in microseconds
// 0° = 540us, 45° = 546us, 90° = 547us, 135° = 541us, 180° = 540us
int servo1Angles[] = {540, 540, 546, 547, 541, 540, 541, 540};
int servo2Angles[] = {540, 540, 546, 547, 541, 540, 540, 540};
int servo3Angles[] = {540, 540, 547, 547, 541, 540, 546, 540};

// Define the sequence of steps
int step = 0;

#line 17 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_021/case_021.ino"
void setup();
#line 29 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_021/case_021.ino"
void loop();
#line 17 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_021/case_021.ino"
void setup() {
  // Attach servos to their respective PWM pins
  servo1.attach(2);  // Servo1 connected to pin 2
  servo2.attach(3);  // Servo2 connected to pin 3
  servo3.attach(4);  // Servo3 connected to pin 4

  // Initialize servos to 0 degrees
  servo1.writeMicroseconds(540);
  servo2.writeMicroseconds(540);
  servo3.writeMicroseconds(540);
}

void loop() {
  // Step 1: All servos at 0 degrees (already initialized)
  delay(2000); // Wait for 2 seconds

  // Step 2: Servo1=0, Servo2=45, Servo3=90
  servo1.writeMicroseconds(servo1Angles[1]);
  servo2.writeMicroseconds(servo2Angles[1]);
  servo3.writeMicroseconds(servo3Angles[1]);
  delay(2000);

  // Step 3: Servo1=45, Servo2=90, Servo3=135
  servo1.writeMicroseconds(servo1Angles[2]);
  servo2.writeMicroseconds(servo2Angles[2]);
  servo3.writeMicroseconds(servo3Angles[2]);
  delay(2000);

  // Step 4: Servo1=90, Servo2=135, Servo3=180
  servo1.writeMicroseconds(servo1Angles[3]);
  servo2.writeMicroseconds(servo2Angles[3]);
  servo3.writeMicroseconds(servo3Angles[3]);
  delay(2000);

  // Step 5: Servo1=135, Servo2=180, Servo3=0
  servo1.writeMicroseconds(servo1Angles[4]);
  servo2.writeMicroseconds(servo2Angles[4]);
  servo3.writeMicroseconds(servo3Angles[4]);
  delay(2000);

  // Step 6: Servo1=180, Servo2=0, Servo3=45
  servo1.writeMicroseconds(servo1Angles[5]);
  servo2.writeMicroseconds(servo2Angles[5]);
  servo3.writeMicroseconds(servo3Angles[5]);
  delay(2000);

  // Step 7: Repeat from step 2
}

