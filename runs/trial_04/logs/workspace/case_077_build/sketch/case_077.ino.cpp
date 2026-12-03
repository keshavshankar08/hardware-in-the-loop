#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_077/case_077.ino"
#include <Servo.h>

// Define pins for the 74HC595 shift register
#define DS_PIN  A0    // Data (DS)
#define SHCP_PIN A1   // Shift Clock (SHCP)
#define STCP_PIN A2   // Store Clock (STCP)

// Define the 7-segment display segments
// Q0 = A, Q1 = B, Q2 = C, Q3 = D, Q4 = E, Q5 = F, Q6 = G, Q7 = DP
// We are using only the first 7 segments (A to G) for the digits 0-9

// Segment patterns for digits 0-9
// Each digit is represented as a 7-segment pattern (0-127)
// 0 = A, B, C, D, E, F
// 1 = B, C
// 2 = A, B, G, E, D
// 3 = A, B, G, C, D
// 4 = F, G, B, C
// 5 = A, F, G, C, D
// 6 = A, F, G, C, D, E
// 7 = A, B, C, D
// 8 = All segments
// 9 = A, B, C, D, F

// Segment patterns for digits 0-9
const byte digitPatterns[10] = {
  B11111111, // 0
  B00000110, // 1
  B10110111, // 2
  B10000111, // 3
  B01001100, // 4
  B01100111, // 5
  B01111111, // 6
  B10011000, // 7
  B11111111, // 8
  B10000111   // 9
};

// Define the button pin
#define BTN_PIN 2

// Define the current number to display
int currentNumber = 0;

// Define the servos
Servo servo1;
Servo servo2;

#line 49 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_077/case_077.ino"
void setup();
#line 75 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_077/case_077.ino"
void loop();
#line 101 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_077/case_077.ino"
void displayNumber(int number);
#line 114 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_077/case_077.ino"
void updateServos(int number);
#line 49 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_077/case_077.ino"
void setup() {
  // Initialize the servos
  servo1.attach(3);
  servo2.attach(4);

  // Set the initial positions of the servos to 0 degrees
  servo1.write(0);
  servo2.write(0);

  // Set the button pin as input with pull-up resistor
  pinMode(BTN_PIN, INPUT_PULLUP);

  // Initialize the shift register
  pinMode(DS_PIN, OUTPUT);
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);

  // Set the OE pin high to enable the shift register outputs
  digitalWrite(STCP_PIN, HIGH);
  digitalWrite(SHCP_PIN, HIGH);
  digitalWrite(DS_PIN, HIGH);

  // Display the initial number (0)
  displayNumber(currentNumber);
}

void loop() {
  // Check if the button is pressed
  if (digitalRead(BTN_PIN) == LOW) {
    // Debounce the button (wait for 0.15 seconds)
    delay(150);
    
    // Check again to confirm the button is still pressed
    if (digitalRead(BTN_PIN) == LOW) {
      // Increment the number
      currentNumber++;
      
      // If the number exceeds 9, reset to 0
      if (currentNumber > 9) {
        currentNumber = 0;
      }
      
      // Update the display
      displayNumber(currentNumber);
      
      // Update the servos based on the current number
      updateServos(currentNumber);
    }
  }
}

// Function to display a number on the 7-segment display
void displayNumber(int number) {
  // Convert the number to a 7-segment pattern
  byte pattern = digitPatterns[number];
  
  // Shift the pattern to the shift register
  shiftOut(DS_PIN, SHCP_PIN, MSBFIRST, pattern);
  
  // Latch the data to the output pins
  digitalWrite(STCP_PIN, HIGH);
  digitalWrite(STCP_PIN, LOW);
}

// Function to update the servo positions based on the current number
void updateServos(int number) {
  // If the number is even, set both servos to 0 degrees
  // If the number is odd, set both servos to 90 degrees
  if (number % 2 == 0) {
    servo1.write(0);
    servo2.write(0);
  } else {
    servo1.write(90);
    servo2.write(90);
  }
}

