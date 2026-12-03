#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_011/case_011.ino"
// Define the pins for the 74HC595 shift register
#define DS_PIN A0  // Data (DS) pin connected to Arduino's A0
#define SHCP_PIN A1 // Shift Clock (SHCP) pin connected to Arduino's A1
#define STCP_PIN A2 // Storage Clock (STCP) pin connected to Arduino's A2

// Segment patterns for the characters '0', 'A', 'P'
// For a common anode 7-segment display, segments are turned on by setting them to LOW
// The pattern is defined as a bitmask where each bit corresponds to a segment:
// Bit 0: A, Bit 1: B, Bit 2: C, Bit 3: D, Bit 4: E, Bit 5: F, Bit 6: G, Bit 7: DP

// Pattern for '0' (A, B, C, D, E, F are on, G and DP are off)
// A=0, B=0, C=0, D=0, E=0, F=0, G=1, DP=1
// Bitmask: 0b00000011 (binary) = 3 (decimal)
const byte SEVSEG_0 = B00000011;

// Pattern for 'A' (A, B, D, E, F, G are on, C and DP are off)
// A=0, B=0, C=1, D=0, E=0, F=0, G=1, DP=1
// Bitmask: 0b00001001 (binary) = 9 (decimal)
const byte SEVSEG_A = B00001001;

// Pattern for 'P' (A, B, D, F, G are on, C, E, and DP are off)
// A=0, B=0, C=1, D=0, E=1, F=0, G=1, DP=1
// Bitmask: 0b00010101 (binary) = 21 (decimal)
const byte SEVSEG_P = B00010101;

// Function to send a byte to the 74HC595 shift register
#line 27 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_011/case_011.ino"
void shiftOut(byte data);
#line 40 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_011/case_011.ino"
void displayChar(byte pattern);
#line 44 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_011/case_011.ino"
void setup();
#line 57 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_011/case_011.ino"
void loop();
#line 27 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_011/case_011.ino"
void shiftOut(byte data) {
  // Shift the data out to the shift register
  for (int i = 0; i < 8; i++) {
    digitalWrite(DS_PIN, (data >> (7 - i)) & 1);
    digitalWrite(SHCP_PIN, LOW);
    digitalWrite(SHCP_PIN, HIGH);
  }
  // Latch the data to the output pins
  digitalWrite(STCP_PIN, LOW);
  digitalWrite(STCP_PIN, HIGH);
}

// Function to display a character on the 7-segment display
void displayChar(byte pattern) {
  shiftOut(pattern);
}

void setup() {
  // Set the shift register pins as outputs
  pinMode(DS_PIN, OUTPUT);
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);

  // Initialize the 7-segment display to be off
  // For a common anode display, all segments are off by default
  // So we can skip this step, but to be safe, we can send a pattern where all segments are off
  // Bitmask: 0b00000000 (binary) = 0 (decimal)
  shiftOut(0);
}

void loop() {
  // Display '0' for 2 seconds
  displayChar(SEVSEG_0);
  delay(2000);

  // Display 'A' for 2 seconds
  displayChar(SEVSEG_A);
  delay(2000);

  // Display 'P' for 2 seconds
  displayChar(SEVSEG_P);
  delay(2000);
}

