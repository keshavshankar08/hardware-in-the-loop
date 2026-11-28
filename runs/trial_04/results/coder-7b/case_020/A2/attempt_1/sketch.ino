#include <Servo.h>

Servo servo1;  // Create a servo object to control servo1

void setup() {
  servo1.attach(2);  // Attach the servo on pin 2 to the servo object
  servo1.write(0);   // Set the servo position to 0 degrees
  delay(2000);      // Wait for the servo to reach the position
}

void loop() {
  for (int pos = 0; pos <= 180; pos += 10) {  // Sweep from 0 to 180 degrees in increments of 10 degrees
    servo1.write(pos);                      // Move the servo to the current position
    delay(2000);                            // Hold the position for 2 seconds
  }

  for (int pos = 180; pos >= 0; pos -= 10) {  // Sweep from 180 to 0 degrees in decrements of 10 degrees
    servo1.write(pos);                      // Move the servo to the current position
    delay(2000);                            // Hold the position for 2 seconds
  }
}
