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
  
  // Set the delay for each LED to turn on
  delay(5000);
  led1.write(1);
  delay(5000);
  led2.write(1);
  delay(5000);
  
  // Set the delay for both LEDs to turn off simultaneously
  delay(5000);
  led1.write(0);
  led2.write(0);
  
  // Set the delay for the sequence to repeat
  delay(5000);
}

void loop() {
  // The loop function is not required for this problem, as the sequence is already defined in the setup function
}
