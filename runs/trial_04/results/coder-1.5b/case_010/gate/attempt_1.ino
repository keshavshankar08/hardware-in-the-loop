#include <Servo.h>

Servo servo; // Create a servo object
int potValue; // Variable to store the value of the potentiometer
int buttonState = LOW; // Variable to store the state of the button
int ledCount = 0; // Variable to keep track of the number of LEDs lit
int reverseOrder = false; // Variable to keep track of the reverse order

void setup() {
  // Initialize the servo
  servo.attach(9); // Attach the servo to pin 9
  // Initialize the potentiometer
  pinMode(pot1, INPUT);
  // Initialize the button
  pinMode(btn1, INPUT_PULLUP);
  // Set the initial state of the LED bar graph
  for (int i = 0; i < 10; i++) {
    digitalWrite(A1 + i, LOW); // Turn off all LEDs
  }
}

void loop() {
  // Read the value of the potentiometer
  potValue = analogRead(pot1);
  // Map the potentiometer value to the number of LEDs lit
  ledCount = map(potValue, 0, 1023, 0, 10);
  // Update the state of the LED bar graph
  for (int i = 0; i < ledCount; i++) {
    digitalWrite(A1 + i, HIGH); // Turn on the LEDs
  }
  for (int i = ledCount; i < 10; i++) {
    digitalWrite(A1 + i, LOW); // Turn off the LEDs
  }
  // Read the state of the button
  buttonState = digitalRead(btn1);
  // If the button is pressed, reverse the order of the LEDs
  if (buttonState == HIGH && !reverseOrder) {
    reverseOrder = true;
    for (int i = 0; i < 10; i++) {
      digitalWrite(A1 + i, LOW); // Turn off all LEDs
    }
    for (int i = 9; i >= 0; i--) {
      digitalWrite(A1 + i, HIGH); // Turn on the LEDs
    }
  } else if (buttonState == LOW && reverseOrder) {
    reverseOrder = false;
    for (int i = 0; i < 10; i++) {
      digitalWrite(A1 + i, LOW); // Turn off all LEDs
    }
    for (int i = 0; i < 10; i++) {
      digitalWrite(A1 + i, HIGH); // Turn on the LEDs
    }
  }
}