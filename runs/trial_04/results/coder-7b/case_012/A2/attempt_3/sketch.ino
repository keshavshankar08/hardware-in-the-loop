#include <Servo.h>

// Define the pins
const int buttonPin = 2; // Button connected to digital pin 2
const int shiftRegisterPin = A0; // Shift register data pin connected to analog pin A0
const int clockPin = A1; // Shift register clock pin connected to analog pin A1
const int latchPin = A2; // Shift register latch pin connected to analog pin A2

// Initialize variables
int buttonState = 0; // Variable to store the button state
int lastButtonState = 0; // Variable to store the last button state for debouncing
int count = 0; // Variable to store the counter value
int lastCount = 0; // Variable to store the last count value for debouncing
unsigned long lastDebounceTime = 0; // Variable to store the last debounce time
unsigned long debounceDelay = 50; // Debounce delay in milliseconds

void setup() {
  // Set the button pin as an input
  pinMode(buttonPin, INPUT_PULLUP);

  // Initialize the shift register pins
  pinMode(shiftRegisterPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(latchPin, OUTPUT);

  // Initialize the 7-segment display
  digitalWrite(latchPin, LOW);
  shiftOut(shiftRegisterPin, clockPin, MSBFIRST, 0); // Clear the display
  digitalWrite(latchPin, HIGH);
}

void loop() {
  // Read the button state
  int reading = digitalRead(buttonPin);

  // Check if the button state has changed
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  // If the button has been pressed for more than the debounce delay
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // If the button is pressed
    if (reading == LOW) {
      // Increment the counter by 3
      count += 3;

      // Wrap the counter around if it exceeds 9
      if (count > 9) {
        count = 0;
      }

      // Update the 7-segment display only if the count has changed
      if (count != lastCount) {
        updateDisplay(count);
        lastCount = count;
      }
    }
  }

  // Save the current button state
  lastButtonState = reading;
}

void updateDisplay(int value) {
  // Convert the count to binary and send it to the shift register
  digitalWrite(latchPin, LOW);
  shiftOut(shiftRegisterPin, clockPin, MSBFIRST, value);
  digitalWrite(latchPin, HIGH);
}
