#include <Servo.h>

// Define the pins for the shift register
const int shiftRegisterDataPin = A0;
const int shiftRegisterClockPin = A1;
const int shiftRegisterLatchPin = A2;

// Define the pins for the servos
Servo servo1;
Servo servo2;
Servo servo3;

// Define the pins for the potentiometers
const int pot1Pin = A3;
const int pot2Pin = A4;

// Define the variables for the 7-segment display
const int segmentPins[] = {2, 3, 4, 5, 6, 7, 8, 9}; // Assuming the 7-segment display is connected to digital pins 2-9
int currentNumber = 0;
int lastNumber = 0;

// Define the variables for the servos
int servo1Angle = 0;
int servo2Angle = 0;
int servo3Angle = 0;
int lastServo1Angle = 0;
int lastServo2Angle = 0;
int lastServo3Angle = 0;

void setup() {
  // Initialize the shift register pins
  pinMode(shiftRegisterDataPin, OUTPUT);
  pinMode(shiftRegisterClockPin, OUTPUT);
  pinMode(shiftRegisterLatchPin, OUTPUT);

  // Initialize the servo motors
  servo1.attach(2);
  servo2.attach(3);
  servo3.attach(4);

  // Initialize the potentiometer pins
  pinMode(pot1Pin, INPUT);
  pinMode(pot2Pin, INPUT);
}

void loop() {
  // Read the value from the first potentiometer and map it to a number between 0 and 9
  int pot1Value = analogRead(pot1Pin);
  int newNumber = map(pot1Value, 0, 1023, 0, 9);

  // Update the 7-segment display only if the value of the potentiometer has changed
  if (newNumber != lastNumber) {
    currentNumber = newNumber;
    update7SegmentDisplay(currentNumber);
    lastNumber = newNumber;
  }

  // Read the value from the second potentiometer and map it to angles for the servos
  int pot2Value = analogRead(pot2Pin);
  int newServo1Angle = map(pot2Value, 0, 1023, 0, 90);
  int newServo2Angle = map(pot2Value, 0, 1023, 90, 180);
  int newServo3Angle = map(pot2Value, 0, 1023, 180, 270);

  // Update the servo motors only if the value of the potentiometer has changed
  if (newServo1Angle != lastServo1Angle) {
    servo1.write(newServo1Angle);
    lastServo1Angle = newServo1Angle;
  }
  if (newServo2Angle != lastServo2Angle) {
    servo2.write(newServo2Angle);
    lastServo2Angle = newServo2Angle;
  }
  if (newServo3Angle != lastServo3Angle) {
    servo3.write(newServo3Angle);
    lastServo3Angle = newServo3Angle;
  }

  // Wait for 2 seconds before updating the display and servos again
  delay(2000);
}

void update7SegmentDisplay(int number) {
  // Clear the shift register
  digitalWrite(shiftRegisterLatchPin, LOW);
  shiftOut(shiftRegisterDataPin, shiftRegisterClockPin, MSBFIRST, 0);
  digitalWrite(shiftRegisterLatchPin, HIGH);

  // Set the 7-segment display to show the current number
  digitalWrite(shiftRegisterLatchPin, LOW);
  shiftOut(shiftRegisterDataPin, shiftRegisterClockPin, MSBFIRST, number);
  digitalWrite(shiftRegisterLatchPin, HIGH);
}
