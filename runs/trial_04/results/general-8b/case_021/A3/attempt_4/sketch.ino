#include <Servo.h>

// Create servo objects
Servo servo1;
Servo servo2;
Servo servo3;

// Define the sequence of steps
int step = 0;

// Define the sequence of angles for each step
int stepAngles[6][3] = {
  {0, 0, 0},   // Step 1: All servos at 0 degrees
  {0, 45, 90}, // Step 2: Servo1=0, Servo2=45, Servo3=90
  {45, 90, 135}, // Step 3: Servo1=45, Servo2=90, Servo3=135
  {90, 135, 180}, // Step 4: Servo1=90, Servo2=135, Servo3=180
  {135, 180, 0}, // Step 5: Servo1=135, Servo2=180, Servo3=0
  {180, 0, 45}  // Step 6: Servo1=180, Servo2=0, Servo3=45
};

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
  // Loop through each step
  for (int i = 0; i < 6; i++) {
    // Move all servos to the current step's angles
    servo1.write(stepAngles[i][0]);
    servo2.write(stepAngles[i][1]);
    servo3.write(stepAngles[i][2]);

    // Wait for 2 seconds
    delay(2000);
  }
}
