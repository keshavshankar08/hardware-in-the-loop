#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_037/case_037.ino"
#include <Servo.h>

// Define servo objects
Servo servo1;
Servo servo2;
Servo servo3;

// Define pin connections for shift register
#define SR_DATA  A0  // DS
#define SR_CLOCK A1  // SHCP
#define SR_LATCH A2  // STCP

// Define pin for potentiometers
#define POT1_PIN A3
#define POT2_PIN A4

// Define segments for 7-segment display
// Segments: A, B, C, D, E, F, G, DP
// For common anode display, segments are active low
// Segment mapping for digits 0-9
int segmentMap[10][8] = {
  {1,1,1,1,1,1,0,0},  // 0
  {0,1,1,0,0,0,0,0},  // 1
  {1,1,0,1,1,0,1,0},  // 2
  {1,1,1,1,0,0,1,0},  // 3
  {0,1,1,0,0,1,1,0},  // 4
  {1,0,1,1,0,1,1,0},  // 5
  {1,0,1,1,1,1,1,0},  // 6
  {1,1,1,0,0,0,0,0},  // 7
  {1,1,1,1,1,1,1,0},  // 8
  {1,1,1,1,0,1,1,0}   // 9
};

// Function to map potentiometer value to angle
#line 35 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_037/case_037.ino"
int mapPotToAngle(int potValue, int minAngle, int maxAngle);
#line 48 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_037/case_037.ino"
void setup();
#line 72 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_037/case_037.ino"
void loop();
#line 145 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_037/case_037.ino"
void updateDisplay(int digit);
#line 35 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_037/case_037.ino"
int mapPotToAngle(int potValue, int minAngle, int maxAngle) {
  int mappedValue = map(potValue, 0, 1023, minAngle, maxAngle);
  return mappedValue;
}

// Variables to store the current state
int currentDigit = 0;
int currentAngle1 = 0;
int currentAngle2 = 90;
int currentAngle3 = 180;

unsigned long lastUpdate = 0;

void setup() {
  // Set shift register pins as outputs
  pinMode(SR_DATA, OUTPUT);
  pinMode(SR_CLOCK, OUTPUT);
  pinMode(SR_LATCH, OUTPUT);

  // Set potentiometer pins as inputs
  pinMode(POT1_PIN, INPUT);
  pinMode(POT2_PIN, INPUT);

  // Attach servos to PWM pins
  servo1.attach(2);
  servo2.attach(3);
  servo3.attach(4);

  // Set initial state for 7-segment display
  updateDisplay(currentDigit);

  // Set initial state for servos
  servo1.write(currentAngle1);
  servo2.write(currentAngle2);
  servo3.write(currentAngle3);
}

void loop() {
  // Read potentiometer values
  int pot1Value = analogRead(POT1_PIN);
  int pot2Value = analogRead(POT2_PIN);

  // Map pot1 to a digit (0-9)
  int digit = map(pot1Value, 0, 1023, 0, 9);
  digit = constrain(digit, 0, 9);

  // Map pot2 to angles for each servo
  int angle1 = mapPotToAngle(pot2Value, 0, 90);
  int angle2 = mapPotToAngle(pot2Value, 90, 180);
  int angle3 = mapPotToAngle(pot2Value, 180, 270);

  // Only update the display if the digit has changed
  if (digit != currentDigit) {
    currentDigit = digit;
    updateDisplay(currentDigit);
  }

  // Only update the servos if the angles have changed
  if (angle1 != currentAngle1) {
    currentAngle1 = angle1;
    servo1.write(currentAngle1);
  }
  if (angle2 != currentAngle2) {
    currentAngle2 = angle2;
    servo2.write(currentAngle2);
  }
  if (angle3 != currentAngle3) {
    currentAngle3 = angle3;
    servo3.write(currentAngle3);
  }

  // Maintain state for 2 seconds
  if (millis() - lastUpdate >= 2000) {
    lastUpdate = millis();
    // Re-read the potentiometers to ensure the state is updated
    pot1Value = analogRead(POT1_PIN);
    pot2Value = analogRead(POT2_PIN);

    // Map pot1 to a digit (0-9)
    digit = map(pot1Value, 0, 1023, 0, 9);
    digit = constrain(digit, 0, 9);

    // Map pot2 to angles for each servo
    angle1 = mapPotToAngle(pot2Value, 0, 90);
    angle2 = mapPotToAngle(pot2Value, 90, 180);
    angle3 = mapPotToAngle(pot2Value, 180, 270);

    // Only update the display if the digit has changed
    if (digit != currentDigit) {
      currentDigit = digit;
      updateDisplay(currentDigit);
    }

    // Only update the servos if the angles have changed
    if (angle1 != currentAngle1) {
      currentAngle1 = angle1;
      servo1.write(currentAngle1);
    }
    if (angle2 != currentAngle2) {
      currentAngle2 = angle2;
      servo2.write(currentAngle2);
    }
    if (angle3 != currentAngle3) {
      currentAngle3 = angle3;
      servo3.write(currentAngle3);
    }
  }
}

// Function to update the 7-segment display
void updateDisplay(int digit) {
  // Send data to shift register
  for (int i = 0; i < 8; i++) {
    digitalWrite(SR_CLOCK, LOW);
    digitalWrite(SR_DATA, segmentMap[digit][i]);
    digitalWrite(SR_CLOCK, HIGH);
    delayMicroseconds(1);
  }
  digitalWrite(SR_LATCH, LOW);
  digitalWrite(SR_LATCH, HIGH);
}

