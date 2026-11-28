#include <Servo.h>

// Create servo objects
Servo servo1;
Servo servo2;
Servo servo3;

void setup() {
  // Attach servos to their respective pins
  servo1.attach(2);
  servo2.attach(3);
  servo3.attach(4);

  // Initialize servos to 0 degrees
  servo1.write(0);
  servo2.write(0);
  servo3.write(0);
}

void loop() {
  // Sequence of operations
  moveServos(0, 0, 0);  // Step 1
  delay(2000);          // Pause for 2 seconds
  moveServos(0, 45, 90); // Step 2
  delay(2000);          // Pause for 2 seconds
  moveServos(45, 90, 135); // Step 3
  delay(2000);          // Pause for 2 seconds
  moveServos(90, 135, 180); // Step 4
  delay(2000);          // Pause for 2 seconds
  moveServos(135, 180, 0); // Step 5
  delay(2000);          // Pause for 2 seconds
  moveServos(180, 0, 45); // Step 6
  delay(2000);          // Pause for 2 seconds
}

// Function to move servos to specified angles
void moveServos(int angle1, int angle2, int angle3) {
  servo1.write(angle1);
  servo2.write(angle2);
  servo3.write(angle3);
}
