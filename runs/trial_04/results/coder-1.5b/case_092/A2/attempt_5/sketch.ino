#include <Servo.h>

Servo pot1;
Servo pot2;
Servo led1;

void setup() {
  // Initialize the potentiometers
  pot1.attach(3);
  pot2.attach(4);
  
  // Initialize the LED
  led1.attach(13);
  
  // Set the initial state of the LED
  led1.write(0);
}

void loop() {
  // Read the values from the potentiometers
  int pot1Value = pot1.read();
  int pot2Value = pot2.read();
  
  // Calculate the brightness level based on the potentiometer values
  int brightness = map(pot1Value, 0, 1023, 0, 255);
  
  // Check if the brightness exceeds the threshold
  if (brightness > pot2Value) {
    // Turn on the LED
    led1.write(brightness);
  } else {
    // Turn off the LED
    led1.write(0);
  }
  
  // Delay for a short period
  delay(10);
}
