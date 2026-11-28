#include <Servo.h>

Servo led1;
Servo led2;

void setup() {
  // Initialize the LED pins as outputs
  led1.attach(2);
  led2.attach(3);
  
  // Set the initial state of the LEDs to off
  led1.write(0);
  led2.write(0);
}

void loop() {
  // Wait for 5 seconds
  delay(5000);
  
  // Turn on led1
  led1.write(1);
  
  // Wait for 5 seconds
  delay(5000);
  
  // Turn on led2
  led2.write(1);
  
  // Wait for 5 seconds
  delay(5000);
  
  // Turn off both LEDs
  led1.write(0);
  led2.write(0);
  
  // Wait for 5 seconds
  delay(5000);
}
