#include <Servo.h>

Servo servo1;  // Create a servo object to control servo1

const int sweepSpeed = 2000;  // Time in microseconds to hold each position
const int stepSize = 10;      // Angle in degrees to move the servo at each step

unsigned long lastPositionChange = 0;  // Variable to store the last position change time

void setup() {
  servo1.attach(2);  // Attach the servo on pin 2 to the servo object
  servo1.write(0);   // Set the servo position to 0 degrees
  delay(2000);      // Wait for the servo to reach the position
}

void loop() {
  for (int pos = 0; pos <= 180; pos += stepSize) {  // Sweep from 0 to 180 degrees in increments of 10 degrees
    servo1.write(pos);                            // Move the servo to the current position
    while (micros() - lastPositionChange < sweepSpeed) {  // Wait until the desired time has passed
      // Do nothing
    }
    lastPositionChange = micros();  // Update the last position change time
  }

  for (int pos = 180; pos >= 0; pos -= stepSize) {  // Sweep from 180 to 0 degrees in decrements of 10 degrees
    servo1.write(pos);                            // Move the servo to the current position
    while (micros() - lastPositionChange < sweepSpeed) {  // Wait until the desired time has passed
      // Do nothing
    }
    lastPositionChange = micros();  // Update the last position change time
  }
}
