#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_092/case_092.ino"
// Define pin connections
const int ledPin = 2; // PWM pin for LED (connected to led1:A)
const int pot1Pin = A3; // Analog pin for pot1 (connected to pot1:SIG)
const int pot2Pin = A4; // Analog pin for pot2 (connected to pot2:SIG)

// Variables to store potentiometer values
int pot1Value = 0;
int pot2Value = 0;

// LED state
bool ledState = false;

#line 13 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_092/case_092.ino"
void setup();
#line 21 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_092/case_092.ino"
void loop();
#line 13 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_092/case_092.ino"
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
  int brightness = map(pot1Value, 0, 1023, 0, 255);

  // Check if brightness value from pot1 exceeds threshold value from pot2
  if (pot1Value > pot2Value) {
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
  Serial.print(" | LED State: ");
  Serial.println(ledState ? "ON" : "OFF");

  // Small delay to avoid overwhelming the serial monitor
  delay(10);
}

