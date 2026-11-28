#include <Arduino.h>

// Define the pins for the 7-segment display
const int segA = 2;
const int segB = 3;
const int segC = 4;
const int segD = 5;
const int segE = 6;
const int segF = 7;
const int segG = 8;
const int segDP = 9;

// Define the pins for the 74HC595 shift register
const int srDS = 10;
const int srSHCP = 11;
const int srSTCP = 12;
const int srOE = 13;
const int srQ0 = 14;
const int srQ1 = 15;
const int srQ2 = 16;
const int srQ3 = 17;
const int srQ4 = 18;
const int srQ5 = 19;
const int srQ6 = 20;
const int srQ7 = 21;

// Define the pins for the push buttons
const int btn1 = 2;
const int btn2 = 4;

// Define the LED pin
const int led1 = 5;

// Initialize the 7-segment display
void setupDisplay() {
  pinMode(segA, OUTPUT);
  pinMode(segB, OUTPUT);
  pinMode(segC, OUTPUT);
  pinMode(segD, OUTPUT);
  pinMode(segE, OUTPUT);
  pinMode(segF, OUTPUT);
  pinMode(segG, OUTPUT);
  pinMode(segDP, OUTPUT);
}

// Initialize the 74HC595 shift register
void setupShiftRegister() {
  pinMode(srDS, OUTPUT);
  pinMode(srSHCP, OUTPUT);
  pinMode(srSTCP, OUTPUT);
  pinMode(srOE, OUTPUT);
  pinMode(srQ0, OUTPUT);
  pinMode(srQ1, OUTPUT);
  pinMode(srQ2, OUTPUT);
  pinMode(srQ3, OUTPUT);
  pinMode(srQ4, OUTPUT);
  pinMode(srQ5, OUTPUT);
  pinMode(srQ6, OUTPUT);
  pinMode(srQ7, OUTPUT);
}

// Initialize the push buttons
void setupButtons() {
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
}

// Initialize the LED
void setupLED() {
  pinMode(led1, OUTPUT);
}

// Function to update the 7-segment display
void updateDisplay(int number) {
  // Convert the number to binary and map it to the 7-segment display positions
  int binary[7] = {number & 1, (number >> 1) & 1, (number >> 2) & 1, (number >> 3) & 1, (number >> 4) & 1, (number >> 5) & 1, (number >> 6) & 1};
  
  // Set the 7-segment display based on the binary values
  digitalWrite(segA, binary[0]);
  digitalWrite(segB, binary[1]);
  digitalWrite(segC, binary[2]);
  digitalWrite(segD, binary[3]);
  digitalWrite(segE, binary[4]);
  digitalWrite(segF, binary[5]);
  digitalWrite(segG, binary[6]);
  digitalWrite(segDP, binary[7]);
}

// Function to check if the number is even
bool isEven(int number) {
  return number % 2 == 0;
}

// Function to update the LED based on the parity of the number
void updateLED(int number) {
  digitalWrite(led1, isEven(number) ? HIGH : LOW);
}

// Main function
void loop() {
  int number = 0;

  // Read the button states
  if (digitalRead(btn1) == LOW) {
    number++;
    if (number > 9) {
      number = 0;
    }
  }
  if (digitalRead(btn2) == LOW) {
    number--;
    if (number < 0) {
      number = 9;
    }
  }

  // Update the display
  updateDisplay(number);

  // Update the LED
  updateLED(number);
}