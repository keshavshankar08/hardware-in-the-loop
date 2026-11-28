#include <Servo.h>

Servo servo1;  // Create a servo object

void setup() {
  // Initialize the serial communication
  Serial.begin(9600);
  
  // Attach the servo to pin 2
  servo1.attach(2);
  
  // Set the servo to 0 degrees
  servo1.write(0);
  
  // Set the delay for each display
  delay(2000);
}

void loop() {
  // Display '0'
  servo1.write(0);
  delay(2000);
  
  // Display 'A'
  servo1.write(90);
  delay(2000);
  
  // Display 'P'
  servo1.write(180);
  delay(2000);
  
  // Reset the servo to 0 degrees
  servo1.write(0);
  delay(2000);
  
  // Repeat the sequence
  delay(2000);
}
