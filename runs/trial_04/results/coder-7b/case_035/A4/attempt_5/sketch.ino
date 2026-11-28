#include <Servo.h>

// Define the shift register pins
const int sr1_DS = A0;
const int sr1_SHCP = A2;
const int sr1_STCP = A1;
const int sr1_OE = A3;

const int sr2_DS = A4;
const int sr2_SHCP = A5;
const int sr2_STCP = A6;
const int sr2_OE = A7;

// Define the 7-segment display pins
const int sevseg1_A = 2;
const int sevseg1_B = 3;
const int sevseg1_C = 4;
const int sevseg1_D = 5;
const int sevseg1_E = 6;
const int sevseg1_F = 7;
const int sevseg1_G = 8;
const int sevseg1_DP = 9;

const int sevseg2_A = 10;
const int sevseg2_B = 11;
const int sevseg2_C = 12;
const int sevseg2_D = 13;
const int sevseg2_E = 14;
const int sevseg2_F = 15;
const int sevseg2_G = 16;
const int sevseg2_DP = 17;

// Define the potentiometer pin
const int pot1_PIN = A3;

// Define the 7-segment display digits
const byte digits[] = {
  0xC0, // 0
  0xF9, // 1
  0xA4, // 2
  0xB0, // 3
  0x99, // 4
  0x92, // 5
  0x82, // 6
  0xF8, // 7
  0x80, // 8
  0x90  // 9
};

// Variable to store the previous potentiometer value
int previousPotValue = -1;

void setup() {
  // Initialize the shift register pins
  pinMode(sr1_DS, OUTPUT);
  pinMode(sr1_SHCP, OUTPUT);
  pinMode(sr1_STCP, OUTPUT);
  pinMode(sr1_OE, OUTPUT);

  pinMode(sr2_DS, OUTPUT);
  pinMode(sr2_SHCP, OUTPUT);
  pinMode(sr2_STCP, OUTPUT);
  pinMode(sr2_OE, OUTPUT);

  // Initialize the 7-segment display pins
  pinMode(sevseg1_A, OUTPUT);
  pinMode(sevseg1_B, OUTPUT);
  pinMode(sevseg1_C, OUTPUT);
  pinMode(sevseg1_D, OUTPUT);
  pinMode(sevseg1_E, OUTPUT);
  pinMode(sevseg1_F, OUTPUT);
  pinMode(sevseg1_G, OUTPUT);
  pinMode(sevseg1_DP, OUTPUT);

  pinMode(sevseg2_A, OUTPUT);
  pinMode(sevseg2_B, OUTPUT);
  pinMode(sevseg2_C, OUTPUT);
  pinMode(sevseg2_D, OUTPUT);
  pinMode(sevseg2_E, OUTPUT);
  pinMode(sevseg2_F, OUTPUT);
  pinMode(sevseg2_G, OUTPUT);
  pinMode(sevseg2_DP, OUTPUT);

  // Initialize the potentiometer pin
  pinMode(pot1_PIN, INPUT);

  // Initialize the 7-segment displays to "00"
  displayNumber(0, 0);
}

void loop() {
  // Read the potentiometer value
  int potValue = analogRead(pot1_PIN);

  // Map the potentiometer value to a range between 0 and 99
  int number = map(potValue, 0, 1023, 0, 99);

  // Check if the potentiometer value has changed
  if (potValue != previousPotValue) {
    // Update the previous potentiometer value
    previousPotValue = potValue;

    // Display the number on the 7-segment displays
    displayNumber(number / 10, number % 10);
  }
}

void displayNumber(int tens, int units) {
  // Clear the shift registers
  digitalWrite(sr1_OE, HIGH);
  digitalWrite(sr2_OE, HIGH);

  // Send the tens digit to the first shift register
  shiftOut(sr1_DS, sr1_SHCP, MSBFIRST, digits[tens]);
  digitalWrite(sr1_STCP, HIGH);
  digitalWrite(sr1_STCP, LOW);

  // Send the units digit to the second shift register
  shiftOut(sr2_DS, sr2_SHCP, MSBFIRST, digits[units]);
  digitalWrite(sr2_STCP, HIGH);
  digitalWrite(sr2_STCP, LOW);

  // Enable the outputs
  digitalWrite(sr1_OE, LOW);
  digitalWrite(sr2_OE, LOW);
}
