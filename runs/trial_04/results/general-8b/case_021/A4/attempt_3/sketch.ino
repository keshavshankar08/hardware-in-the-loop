#include <Servo.h>

// Create servo objects
Servo servo1;
Servo servo2;
Servo servo3;

// Define the sequence of angles for each servo
int servo1Angles[] = {0, 0, 45, 90, 135, 180, 135, 180};
int servo2Angles[] = {0, 0, 45, 90, 135, 180, 0, 0};
int servo3Angles[] = {0, 0, 90, 135, 180, 0, 45, 0};

// Define the sequence of steps
int step = 0;

// Define the number of steps in the sequence
int numSteps = 7;

// Define the number of steps between each angle change
int stepsPerAngle = 10;

// Define the delay between each step in the sequence
int stepDelay = 2000;

void setup() {
  // Attach servos to their respective PWM pins
  servo1.attach(2);  // Servo1 connected to pin 2
  servo2.attach(3);  // Servo2 connected to pin 3
  servo3.attach(4);  // Servo3 connected to pin 4

  // Initialize servos to 0 degrees
  servo1.write(0);
  servo2.write(0);
  servo3.write(0);
}

void loop() {
  // Step 1: All servos at 0 degrees (already initialized)
  delay(stepDelay); // Wait for 2 seconds

  // Step 2: Servo1=0, Servo2=45, Servo3=90
  for (int i = 0; i < stepsPerAngle; i++) {
    servo1.write(map(i, 0, stepsPerAngle, 0, servo1Angles[1]));
    servo2.write(map(i, 0, stepsPerAngle, 0, servo2Angles[1]));
    servo3.write(map(i, 0, stepsPerAngle, 0, servo3Angles[1]));
    delay(100); // Small delay to ensure smooth motion
  }
  delay(stepDelay); // Wait for 2 seconds

  // Step 3: Servo1=45, Servo2=90, Servo3=135
  for (int i = 0; i < stepsPerAngle; i++) {
    servo1.write(map(i, 0, stepsPerAngle, 0, servo1Angles[2]));
    servo2.write(map(i, 0, stepsPerAngle, 0, servo2Angles[2]));
    servo3.write(map(i, 0, stepsPerAngle, 0, servo3Angles[2]));
    delay(100); // Small delay to ensure smooth motion
  }
  delay(stepDelay); // Wait for 2 seconds

  // Step 4: Servo1=90, Servo2=135, Servo3=180
  for (int i = 0; i < stepsPerAngle; i++) {
    servo1.write(map(i, 0, stepsPerAngle, 0, servo1Angles[3]));
    servo2.write(map(i, 0, stepsPerAngle, 0, servo2Angles[3]));
    servo3.write(map(i, 0, stepsPerAngle, 0, servo3Angles[3]));
    delay(100); // Small delay to ensure smooth motion
  }
  delay(stepDelay); // Wait for 2 seconds

  // Step 5: Servo1=135, Servo2=180, Servo3=0
  for (int i = 0; i < stepsPerAngle; i++) {
    servo1.write(map(i, 0, stepsPerAngle, 0, servo1Angles[4]));
    servo2.write(map(i, 0, stepsPerAngle, 0, servo2Angles[4]));
    servo3.write(map(i, 0, stepsPerAngle, 0, servo3Angles[4]));
    delay(100); // Small delay to ensure smooth motion
  }
  delay(stepDelay); // Wait for 2 seconds

  // Step 6: Servo1=180, Servo2=0, Servo3=45
  for (int i = 0; i < stepsPerAngle; i++) {
    servo1.write(map(i, 0, stepsPerAngle, 0, servo1Angles[5]));
    servo2.write(map(i, 0, stepsPerAngle, 0, servo2Angles[5]));
    servo3.write(map(i, 0, stepsPerAngle, 0, servo3Angles[5]));
    delay(100); // Small delay to ensure smooth motion
  }
  delay(stepDelay); // Wait for 2 seconds

  // Step 7: Repeat from step 2
  step = 1;
}
