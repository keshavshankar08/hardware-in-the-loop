#include <Servo.h>

Servo servo1;  // Create a servo object to control servo1
const int servoPin = 2;  // Pin where the servo is connected
const int stepSize = 10;  // Step size in degrees
const int holdTime = 2000;  // Time to hold each position in milliseconds
unsigned long previousMillis = 0;  // Variable to store the last time the servo moved
const long interval = 100;  // Interval at which to move the servo (in milliseconds)

void setup() {
  servo1.attach(servoPin);  // Attach the servo on pin 2 to the servo object
  servo1.write(0);  // Set the servo position to 0 degrees
  delay(2000);  // Wait for the servo to reach the position
}

void loop() {
  unsigned long currentMillis = millis();  // Get the current time

  if (currentMillis - previousMillis >= interval) {  // Check if it's time to move the servo
    previousMillis = currentMillis;  // Update the previous time

    int currentPosition = servo1.read();  // Get the current position of the servo

    if (currentPosition < 180) {  // If the servo is not at the maximum position
      servo1.write(currentPosition + stepSize);  // Move the servo forward
    } else {  // If the servo is at the maximum position
      servo1.write(currentPosition - stepSize);  // Move the servo backward
    }
  }

  delay(holdTime);  // Hold the position for 2 seconds
}
