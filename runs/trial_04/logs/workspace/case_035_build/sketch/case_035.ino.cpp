#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_035/case_035.ino"
// Define pins for shift registers
#define SR1_DATA  A0
#define SR1_CLOCK A1
#define SR1_LATCH A2

#define SR2_DATA  A3  // SR2's DS pin is connected to SR1's Q7S
#define SR2_CLOCK A1  // SR2's SHCP is connected to SR1's SHCP
#define SR2_LATCH A2  // SR2's STCP is connected to SR1's STCP

// Segment patterns for digits 0-9 (common anode)
// A B C D E F G DP
// 0 1 2 3 4 5 6 7
// 0 = all segments off (all HIGH)
// 1 = segment A on (bit 0 = LOW)
// 2 = segments A, B, C, D, E, F on (bits 0-5 = LOW)
// etc.
const byte digitPatterns[10] = {
  B00000000, // 0 (all segments off)
  B11111111, // 1 (A on)
  B11111111, // 2 (A, B, C, D, E, F on)
  B11111111, // 3 (A, B, C, D, E, F on)
  B11111111, // 4 (A, B, C, D, E, F on)
  B11111111, // 5 (A, B, C, D, E, F on)
  B11111111, // 6 (A, B, C, D, E, F on)
  B11111111, // 7 (A, B, C, D, E, F on)
  B11111111, // 8 (all segments on)
  B11111111  // 9 (A, B, C, D, E, F on)
};

// Function to display a digit on a 7-segment display
#line 31 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_035/case_035.ino"
void displayDigit(byte digit, byte srDataPin, byte srClockPin, byte srLatchPin);
#line 47 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_035/case_035.ino"
void updateDisplays(int value);
#line 63 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_035/case_035.ino"
void setup();
#line 77 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_035/case_035.ino"
void loop();
#line 31 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_035/case_035.ino"
void displayDigit(byte digit, byte srDataPin, byte srClockPin, byte srLatchPin) {
  // Ensure the digit is within 0-9
  if (digit > 9) digit = 9;
  
  // Set the segment pattern for the digit
  byte pattern = digitPatterns[digit];
  
  // Shift the pattern to the shift register
  shiftOut(srDataPin, srClockPin, MSBFIRST, pattern);
  
  // Latch the data to the output pins
  digitalWrite(srLatchPin, HIGH);
  digitalWrite(srLatchPin, LOW);
}

// Function to update both 7-segment displays
void updateDisplays(int value) {
  // Ensure the value is within 0-99
  if (value < 0) value = 0;
  if (value > 99) value = 99;
  
  // Extract tens and units digits
  int tens = value / 10;
  int units = value % 10;
  
  // Display the tens digit on sevseg1 (connected to sr1)
  displayDigit(tens, SR1_DATA, SR1_CLOCK, SR1_LATCH);
  
  // Display the units digit on sevseg2 (connected to sr2)
  displayDigit(units, SR2_DATA, SR2_CLOCK, SR2_LATCH);
}

void setup() {
  // Set shift register pins as outputs
  pinMode(SR1_DATA, OUTPUT);
  pinMode(SR1_CLOCK, OUTPUT);
  pinMode(SR1_LATCH, OUTPUT);
  
  pinMode(SR2_DATA, OUTPUT);
  pinMode(SR2_CLOCK, OUTPUT);
  pinMode(SR2_LATCH, OUTPUT);
  
  // Initialize displays to show "00"
  updateDisplays(0);
}

void loop() {
  // Read the potentiometer value
  int potValue = analogRead(A3); // A3 is connected to pot1:SIG
  
  // Map the potentiometer value to 0-99
  int mappedValue = map(potValue, 0, 1023, 0, 99);
  
  // Update the 7-segment displays
  updateDisplays(mappedValue);
  
  // Small delay to avoid rapid updates
  delay(10);
}

