#include <Servo.h>

// Define pin connections
const int shiftRegisterDataPin = A0;
const int shiftRegisterClockPin = A1;
const int shiftRegisterLatchPin = A2;
const int ledPin = 2;
const int button1Pin = 3;
const int button2Pin = 4;

// Initialize variables
int currentNumber = 0;
bool button1Pressed = false;
bool button2Pressed = false;

void setup() {
  // Set pin modes
  pinMode(ledPin, OUTPUT);
  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);

  // Initialize shift register
  pinMode(shiftRegisterDataPin, OUTPUT);
  pinMode(shiftRegisterClockPin, OUTPUT);
  pinMode(shiftRegisterLatchPin, OUTPUT);

  // Initialize LED state
  digitalWrite(ledPin, LOW);

  // Initialize 7-segment display
  updateDisplay();
}

void loop() {
  // Read button states
  button1Pressed = digitalRead(button1Pin) == LOW;
  button2Pressed = digitalRead(button2Pin) == LOW;

  // Debounce buttons
  delay(150);

  // Handle button presses
  if (button1Pressed) {
    currentNumber = (currentNumber + 1) % 10;
    updateDisplay();
  }

  if (button2Pressed) {
    currentNumber = (currentNumber - 1 + 10) % 10;
    updateDisplay();
  }

  // Update LED state
  digitalWrite(ledPin, currentNumber % 2 == 0);
}

void updateDisplay() {
  // Convert number to 7-segment display values
  byte segValues[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90};

  // Send data to shift register
  digitalWrite(shiftRegisterLatchPin, LOW);
  shiftOut(shiftRegisterDataPin, shiftRegisterClockPin, MSBFIRST, segValues[currentNumber]);
  digitalWrite(shiftRegisterLatchPin, HIGH);
}
