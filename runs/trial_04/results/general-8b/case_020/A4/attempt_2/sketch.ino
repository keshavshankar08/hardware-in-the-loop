#include <Servo.h>

// Create a Servo object
Servo servo1;

// Define the positions in degrees
int positions[] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160, 170, 180};

// Index to track the current position
int index = 0;

// Function to convert degrees to pulse width (in microseconds)
unsigned int degToMicros(int degrees) {
  return 544 + (degrees * 1.8); // Standard formula for standard servo
}

void setup() {
  // Attach the servo to the PWM pin (pin 2)
  servo1.attach(2);
  
  // Set the initial position to 0 degrees
  servo1.write(0);
  delay(2000); // Wait for 2 seconds to stabilize
}

void loop() {
  // Move from 0 to 180 degrees
  for (int i = 0; i < 18; i++) {
    servo1.write(positions[i]);
    delay(2000); // Hold each position for 2 seconds
  }

  // Move from 180 to 0 degrees
  for (int i = 17; i >= 0; i--) {
    servo1.write(positions[i]);
    delay(2000); // Hold each position for 2 seconds
  }
}
