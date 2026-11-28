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
  // Loop to repeat the sequence of turning on and off the LEDs
  for (int i = 0; i < 3; i++) {
    // Turn on LED1
    led1.write(1);
    delay(5000);
    
    // Turn on LED2
    led2.write(1);
    delay(5000);
    
    // Turn off both LEDs simultaneously
    led1.write(0);
    led2.write(0);
    delay(5000);
  }
}
