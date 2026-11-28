// Define the pins for the LED and potentiometers
const int ledPin = 2; // PWM pin for LED
const int pot1Pin = A3; // Analog pin for pot1
const int pot2Pin = A4; // Analog pin for pot2

void setup() {
  // Initialize the LED pin as an output
  pinMode(ledPin, OUTPUT);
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
    analogWrite(ledPin, brightness);
  } else {
    // Turn off the LED
    analogWrite(ledPin, 0);
  }
}
