// Include necessary libraries
#include <Servo.h>

// Define pin connections
const int ledPin = 2; // PWM pin for LED (connected to led1:A)
const int pot1Pin = A3; // Analog pin for pot1 (connected to pot1:SIG)
const int pot2Pin = A4; // Analog pin for pot2 (connected to pot2:SIG)

// Variables to store potentiometer values
int pot1Value = 0;
int pot2Value = 0;

// Variables to store mapped brightness values
int brightness = 0;
int threshold = 0;

// LED state
bool ledState = false;

void setup() {
  // Initialize LED pin as PWM output
  pinMode(ledPin, OUTPUT);
  
  // Initialize serial communication for debugging
  Serial.begin(9600);
}

void loop() {
  // Read potentiometer values
  pot1Value = analogRead(pot1Pin);
  pot2Value = analogRead(pot2Pin);

  // Map potentiometer values to brightness range (0-255)
  brightness = map(pot1Value, 0, 1023, 0, 255);
  threshold = map(pot2Value, 0, 103, 0, 255); // Map to 0-255 for comparison

  // Check if brightness exceeds threshold
  if (brightness > threshold) {
    // Turn on LED at the brightness level set by pot1
    analogWrite(ledPin, brightness);
    ledState = true;
  } else {
    // Turn off LED
    analogWrite(ledPin, 0);
    ledState = false;
  }

  // Debug output
  Serial.print("Pot1: ");
  Serial.print(pot1Value);
  Serial.print(" | Pot2: ");
  Serial.print(pot2Value);
  Serial.print(" | Brightness: ");
  Serial.print(brightness);
  Serial.print(" | Threshold: ");
  Serial.print(threshold);
  Serial.print(" | LED State: ");
  Serial.println(ledState ? "ON" : "OFF");

  // Small delay to avoid overwhelming the serial monitor
  delay(10);
}
