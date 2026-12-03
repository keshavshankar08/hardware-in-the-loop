#include <Servo.h>

// Define the pins
const int buttonPin = 2; // Button connected to digital pin 2
const int shiftRegisterDS = A0; // Data pin of the shift register
const int shiftRegisterSHCP = A1; // Clock pin of the shift register
const int shiftRegisterSTCP = A2; // Latch pin of the shift register
const int servo1Pin = 3; // PWM pin for servo 1
const int servo2Pin = 4; // PWM pin for servo 2

// Initialize the servo objects
Servo servo1;
Servo servo2;

// Initialize variables
int currentNumber = 0;
bool buttonPressed = false;

void setup() {
  // Set the button pin as an input
  pinMode(buttonPin, INPUT_PULLUP);

  // Initialize the servo motors
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Initialize the shift register pins
  pinMode(shiftRegisterDS, OUTPUT);
  pinMode(shiftRegisterSHCP, OUTPUT);
  pinMode(shiftRegisterSTCP, OUTPUT);

  // Display "0" on the 7-segment display
  displayNumber(currentNumber);
}

void loop() {
  // Check if the button is pressed
  if (digitalRead(buttonPin) == LOW && !buttonPressed) {
    buttonPressed = true;
    currentNumber = (currentNumber + 1) % 10; // Increment the number and reset if it exceeds 9
    displayNumber(currentNumber); // Update the 7-segment display
    updateServos(currentNumber); // Update the servo positions
  }

  // Check if the button is released
  if (digitalRead(buttonPin) == HIGH) {
    buttonPressed = false;
  }
}

void displayNumber(int number) {
  // Define the segment patterns for digits 0-9
  byte segmentPatterns[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90};

  // Clear the shift register
  digitalWrite(shiftRegisterSTCP, LOW);
  digitalWrite(shiftRegisterSHCP, LOW);

  // Send the segment pattern for the current number
  shiftOut(shiftRegisterDS, shiftRegisterSHCP, MSBFIRST, segmentPatterns[number]);

  // Latch the data to the shift register
  digitalWrite(shiftRegisterSTCP, HIGH);

  // Add a delay to allow the shift register to properly update the segments
  delay(10);
}

void updateServos(int number) {
  // Move servo 1 to 0° if the number is even, otherwise to 90°
  servo1.write(number % 2 == 0 ? 0 : 90);

  // Move servo 2 to 0° if the number is even, otherwise to 90°
  servo2.write(number % 2 == 0 ? 0 : 90);
}
