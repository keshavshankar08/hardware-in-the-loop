#include <Servo.h>

// Define the shift register pins
const int dataPin = A0;
const int clockPin = A1;
const int latchPin = A2;

// Define the 7-segment display segments
const byte seg0 = 0b11111100; // '0'
const byte segA = 0b01100000; // 'A'
const byte segP = 0b11100010; // 'P'

void setup() {
  // Set the shift register pins as outputs
  pinMode(dataPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(latchPin, OUTPUT);

  // Initialize the 7-segment display to off
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, 0);
  digitalWrite(latchPin, HIGH);
}

void loop() {
  // Display '0' for 2 seconds
  displayCharacter(seg0);
  delay(2000);

  // Display 'A' for 2 seconds
  displayCharacter(segA);
  delay(2000);

  // Display 'P' for 2 seconds
  displayCharacter(segP);
  delay(2000);
}

void displayCharacter(byte character) {
  // Latch the shift register to update the display
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, character);
  digitalWrite(latchPin, HIGH);
}
