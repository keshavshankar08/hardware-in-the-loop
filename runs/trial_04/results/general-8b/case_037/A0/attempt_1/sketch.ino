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

// Function to map potentiometer value to angle
int mapPotToAngle(int potValue, int minAngle, int maxAngle) {
  int mappedValue = map(potValue, 0, 1023, minAngle, maxAngle);
  return mappedValue;
}

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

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
  int initialDigit = 0;
  updateDisplay(initialDigit);

  // Set initial state for servos
  int initialAngle1 = 0;
  int initialAngle2 = 90;
  int initialAngle3 = 180;
  servo1.write(initialAngle1);
  servo2.write(initialAngle2);
  servo3.write(initialAngle3);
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

  // Update 7-segment display
  updateDisplay(digit);

  // Update servo positions
  servo1.write(angle1);
  servo2.write(angle2);
  servo3.write(angle3);

  // Maintain state for 2 seconds
  delay(2000);
}
