#include <Servo.h>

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

// Define the pin for the pushbutton
const int btn1 = 22;

// Initialize the 7-segment display
void setup() {
  // Set the pins for the 7-segment display as outputs
  pinMode(segA, OUTPUT);
  pinMode(segB, OUTPUT);
  pinMode(segC, OUTPUT);
  pinMode(segD, OUTPUT);
  pinMode(segE, OUTPUT);
  pinMode(segF, OUTPUT);
  pinMode(segG, OUTPUT);
  pinMode(segDP, OUTPUT);

  // Set the pins for the 74HC595 shift register as outputs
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

  // Set the pin for the pushbutton as input with internal pull-up resistor
  pinMode(btn1, INPUT_PULLUP);

  // Initialize the 7-segment display to show 0
  displayNumber(0);
}

// Function to display a number on the 7-segment display
void displayNumber(int number) {
  // Define the segments for each digit
  const int segments[10] = {
    B0011111, // 0
    B0000011, // 1
    B0011001, // 2
    B0011101, // 3
    B0000111, // 4
    B0011011, // 5
    B0011110, // 6
    B0000000, // 7
    B0011111, // 8
    B0011011 // 9
  };

  // Clear the display
  digitalWrite(segA, LOW);
  digitalWrite(segB, LOW);
  digitalWrite(segC, LOW);
  digitalWrite(segD, LOW);
  digitalWrite(segE, LOW);
  digitalWrite(segF, LOW);
  digitalWrite(segG, LOW);
  digitalWrite(segDP, LOW);

  // Display the current number
  for (int i = 0; i < 4; i++) {
    int digit = number % 10;
    for (int j = 0; j < 7; j++) {
      digitalWrite(segments[j], (digit >> j) & 1);
    }
    number /= 10;
  }
}

// Function to handle button press
void buttonPressed() {
  static int lastState = HIGH;
  int currentState = digitalRead(btn1);
  if (currentState == LOW && lastState == HIGH) {
    static int count = 0;
    count += 3;
    if (count >= 10) {
      count = 0;
    }
    displayNumber(count);
  }
  lastState = currentState;
}

void loop() {
  // Check if the button is pressed
  buttonPressed();
}
