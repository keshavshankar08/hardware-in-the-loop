#include <Servo.h>

// Define the pins
const int led1Pin = 2;
const int led2Pin = 3;
const int sevseg1Pin = A0;
const int servo1Pin = 4;
const int servo2Pin = 5;

// Initialize the servos
Servo servo1;
Servo servo2;

// Variables for LED control
bool led1State = false;
bool led2State = true;

// Variables for 7-segment display
int sevsegCount = 0;

// Variables for servo control
int servo1Angle = 0;
int servo2Angle = 180;
int servo1Direction = 1;
int servo2Direction = -1;

void setup() {
  // Initialize the LED pins
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);

  // Initialize the 7-segment display
  pinMode(sevseg1Pin, OUTPUT);

  // Attach the servos
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Set initial servo positions
  servo1.write(servo1Angle);
  servo2.write(servo2Angle);
}

void loop() {
  // LED control
  digitalWrite(led1Pin, led1State);
  digitalWrite(led2Pin, led2State);
  led1State = !led1State;
  led2State = !led2State;
  delay(2000);

  // 7-segment display control
  digitalWrite(sevseg1Pin, sevsegCount);
  delay(2000);
  sevsegCount = (sevsegCount + 1) % 10;

  // Servo control
  servo1.write(servo1Angle);
  servo2.write(servo2Angle);
  servo1Angle += servo1Direction;
  servo2Angle += servo2Direction;

  // Check if servos need to change direction
  if (servo1Angle == 180 || servo1Angle == 0) {
    servo1Direction *= -1;
  }
  if (servo2Angle == 180 || servo2Angle == 0) {
    servo2Direction *= -1;
  }

  // Wait for the servos to reach the new position
  delay(2000);
}
