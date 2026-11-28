#include <Servo.h>

// Define the pins
const int potPin = A3; // Potentiometer connected to analog pin A3
const int buttonPin = 12; // Button connected to digital pin 12
const int ledPins[] = {A1, A2, A3, A4, A5, A6, A7, A8, A9, A10}; // LED bar graph pins

int potValue = 0; // Variable to store the potentiometer value
int ledCount = 0; // Variable to store the number of LEDs to light up
int buttonState = 0; // Variable to store the button state
int lastButtonState = 0; // Variable to store the last button state
int buttonPressed = 0; // Variable to store whether the button is pressed

void setup() {
  // Initialize the button pin as an input
  pinMode(buttonPin, INPUT_PULLUP);

  // Initialize the LED pins as outputs
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  // Read the state of the button
  buttonState = digitalRead(buttonPin);

  // Check if the button has been pressed
  if (buttonState != lastButtonState) {
    if (buttonState == LOW) {
      buttonPressed = !buttonPressed;
    }
  }
  lastButtonState = buttonState;

  // Read the value of the potentiometer
  potValue = analogRead(potPin);

  // Calculate the number of LEDs to light up
  ledCount = map(potValue, 0, 1023, 0, 10);

  // Light up the LEDs
  if (buttonPressed) {
    for (int i = 0; i < 10; i++) {
      digitalWrite(ledPins[9 - i], i < ledCount ? HIGH : LOW);
    }
  } else {
    for (int i = 0; i < 10; i++) {
      digitalWrite(ledPins[i], i < ledCount ? HIGH : LOW);
    }
  }
}
