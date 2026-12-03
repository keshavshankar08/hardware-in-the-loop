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

// Define the pins for the shift register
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

// Define the pins for the servo motors
const int servo1PWM = 2;
const int servo2PWM = 3;
const int servo3PWM = 4;

// Define the potentiometers
const int pot1 = 5;
const int pot2 = 6;

// Define the mapping of potentiometer values to 7-segment display numbers
const int pot1ToNumber[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

// Define the mapping of potentiometer values to servo angles
const int pot2ToAngle[10] = {0, 90, 180, 270};

// Initialize the 7-segment display
void setup7Segment() {
  pinMode(segA, OUTPUT);
  pinMode(segB, OUTPUT);
  pinMode(segC, OUTPUT);
  pinMode(segD, OUTPUT);
  pinMode(segE, OUTPUT);
  pinMode(segF, OUTPUT);
  pinMode(segG, OUTPUT);
  pinMode(segDP, OUTPUT);
}

// Initialize the shift register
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

// Initialize the servo motors
void setupServos() {
  Servo servo1 = Servo();
  servo2 = Servo();
  servo3 = Servo();
  servo1.attach(servo1PWM);
  servo2.attach(servo2PWM);
  servo3.attach(servo3PWM);
}

// Function to update the 7-segment display
void update7Segment(int number) {
  // Map the number to the corresponding 7-segment display segments
  int segments[7] = {0, 0, 0, 0, 0, 0, 0};
  if (number == 0) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // C
    segments[3] = 1; // D
    segments[4] = 1; // E
    segments[5] = 1; // F
    segments[6] = 1; // G
  } else if (number == 1) {
    segments[0] = 1; // B
    segments[1] = 1; // C
  } else if (number == 2) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // D
    segments[3] = 1; // E
    segments[4] = 1; // G
  } else if (number == 3) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // D
    segments[3] = 1; // E
    segments[5] = 1; // F
  } else if (number == 4) {
    segments[0] = 1; // B
    segments[1] = 1; // C
    segments[2] = 1; // D
    segments[4] = 1; // G
  } else if (number == 5) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // D
    segments[3] = 1; // E
    segments[5] = 1; // F
    segments[6] = 1; // G
  } else if (number == 6) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // D
    segments[3] = 1; // E
    segments[4] = 1; // G
    segments[6] = 1; // F
  } else if (number == 7) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // C
  } else if (number == 8) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // C
    segments[3] = 1; // D
    segments[4] = 1; // E
    segments[5] = 1; // F
    segments[6] = 1; // G
  } else if (number == 9) {
    segments[0] = 1; // A
    segments[1] = 1; // B
    segments[2] = 1; // C
    segments[3] = 1; // D
    segments[4] = 1; // E
    segments[5] = 1; // F
    segments[6] = 1; // G
  }

  // Set the 7-segment display segments
  digitalWrite(segA, segments[0]);
  digitalWrite(segB, segments[1]);
  digitalWrite(segC, segments[2]);
  digitalWrite(segD, segments[3]);
  digitalWrite(segE, segments[4]);
  digitalWrite(segF, segments[5]);
  digitalWrite(segG, segments[6]);
  digitalWrite(segDP, segments[7]);
}

// Function to update the servo motors
void updateServos(int angle) {
  servo1.write(angle);
  servo2.write(angle);
  servo3.write(angle);
}

// Main function
void setup() {
  setup7Segment();
  setupShiftRegister();
  setupServos();
}

void loop() {
  // Read the value of the first potentiometer
  int pot1Value = analogRead(pot1);
  int number = pot1ToNumber[pot1Value / 1023 * 9]; // Map the potentiometer value to a number between 0 and 9

  // Read the value of the second potentiometer
  int pot2Value = analogRead(pot2);
  int angle = pot2ToAngle[pot2Value / 1023 * 9]; // Map the potentiometer value to an angle between 0 and 90 degrees

  // Update the 7-segment display
  update7Segment(number);

  // Update the servo motors
  updateServos(angle);

  // Wait for 2 seconds
  delay(2000);
}