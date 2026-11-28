#include <Servo.h>

Servo servo1;

void setup() {
  // Initialize the servo
  servo1.attach(2); // Attach the servo to pin 2
  servo1.write(0); // Set the servo to 0°
  delay(2000); // Wait for 2 seconds
}

void loop() {
  // Move the servo from 0° to 180°
  for (int i = 0; i <= 180; i += 10) {
    servo1.write(i); // Set the servo position
    delay(200); // Hold the position for 200 milliseconds
  }
  
  // Move the servo from 180° to 0°
  for (int i = 180; i >= 0; i -= 10) {
    servo1.write(i); // Set the servo position
    delay(200); // Hold the position for 200 milliseconds
  }
}
