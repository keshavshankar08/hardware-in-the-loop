#include <Servo.h>

// Create a Servo object
Servo servo1;

// Define the pulse widths for each 10° increment
// Based on measured values: 540us for 0°, 546us for 10°, 540us for 20°, etc.
// Each 10° increment = 6 µs
int pulseWidths[] = {540, 546, 540, 546, 540, 546, 540, 546, 540, 546, 540, 546, 540, 546, 540, 546, 540, 546, 540};

// Index to track the current position
int index = 0;

void setup() {
  // Attach the servo to the PWM pin (pin 2)
  servo1.attach(2);
  
  // Set the initial position to 0 degrees
  servo1.writeMicroseconds(540);
  delay(2000); // Wait for 2 seconds to stabilize
}

void loop() {
  // Move from 0° to 180° in 10° increments
  for (int i = 0; i < 19; i++) {
    servo1.writeMicroseconds(pulseWidths[i]);
    delay(2000); // Hold each position for 2 seconds
  }

  // Move from 180° to 0° in 10° decrements
  for (int i = 18; i >= 0; i--) {
    servo1.writeMicroseconds(pulseWidths[i]);
    delay(2000); // Hold each position for 2 seconds
  }
}
