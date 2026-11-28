#include <Servo.h>

Servo servo1;
Servo servo2;

void setup() {
  // Initialize the servo objects
  servo1.attach(5);
  servo2.attach(6);
  
  // Set the initial positions of the servos
  servo1.write(0);
  servo2.write(180);
  
  // Turn off all LEDs
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);
}

void loop() {
  // Move Servo1
  for (int i = 0; i <= 180; i += 30) {
    servo1.write(i);
    delay(2000);
  }
  
  // Move Servo2
  for (int i = 180; i >= 0; i -= 30) {
    servo2.write(i);
    delay(2000);
  }
  
  // Turn on LED3
  digitalWrite(4, HIGH);
  
  // Wait for 2 seconds
  delay(2000);
  
  // Turn off LED3
  digitalWrite(4, LOW);
  
  // Reset servos to initial positions
  servo1.write(0);
  servo2.write(180);
  
  // Wait for 2 seconds
  delay(2000);
}
