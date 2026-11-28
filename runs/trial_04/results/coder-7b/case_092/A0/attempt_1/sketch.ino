// Include the Servo library to control the LED brightness
#include <Servo.h>

// Define the pins for the LED and potentiometers
const int ledPin = 2; // PWM pin for LED
const int pot1Pin = A3; // Analog pin for pot1
const int pot2Pin = A4; // Analog pin for pot2

// Create a Servo object to control the LED brightness
Servo ledServo;

void setup() {
  // Initialize the LED pin as an output
  pinMode(ledPin, OUTPUT);
  
  // Attach the Servo object to the LED pin
  ledServo.attach(ledPin);
  
  // Initialize the LED to be off
  ledServo.write(0);
}

void loop() {
  // Read the values from the potentiometers
  int pot1Value = analogRead(pot1Pin);
  int pot2Value = analogRead(pot2Pin);
  
  // Map the pot1Value to a brightness level between 0 and 255
  int brightness = map(pot1Value, 0, 1023, 0, 255);
  
  // Check if the brightness exceeds the threshold
  if (brightness > pot2Value) {
    // Turn on the LED at the brightness level set by pot1
    ledServo.write(brightness);
  } else {
    // Turn off the LED
    ledServo.write(0);
  }
}
