#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_090/case_090.ino"
#include <Servo.h>

// Define servo objects
Servo servo1;
Servo servo2;

// Define LED pins (based on connections)
const int led1Pin = 2;  // LED1 connected to pin 2
const int led2Pin = 3;  // LED2 connected to pin 3
const int led3Pin = 4;  // LED3 connected to pin 4

// Define servo control pins (based on connections)
const int servo1Pin = 5;  // Servo1 connected to pin 5
const int servo2Pin = 6;  // Servo2 connected to pin 6

// Variables to track servo positions and states
int servo1Angle = 0;
int servo2Angle = 180;
bool servo1Moving = false;
bool servo2Moving = false;
bool bothServosDone = false;

// Variables to track time for delays
unsigned long lastServo1Move = 0;
unsigned long lastServo2Move = 0;
unsigned long lastLed3On = 0;

#line 28 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_090/case_090.ino"
void setup();
#line 48 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_090/case_090.ino"
void loop();
#line 28 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_090/case_090.ino"
void setup() {
  // Initialize LED pins as outputs
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(led3Pin, OUTPUT);

  // Attach servos to their respective pins
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Initialize LEDs to off
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);
  digitalWrite(led3Pin, LOW);

  // Set initial positions of servos
  servo1.write(0);
  servo2.write(180);
}

void loop() {
  // Check if both servos have reached their target positions
  if (servo1Angle == 180 && servo2Angle == 0) {
    // Both servos have reached their target positions
    bothServosDone = true;
    digitalWrite(led3Pin, HIGH);  // Turn on LED3
    lastLed3On = millis();  // Record the time LED3 was turned on
  } else if (bothServosDone) {
    // LED3 has been on for 2 seconds, reset the cycle
    if (millis() - lastLed3On >= 2000) {
      // Reset servos to their initial positions
      servo1.write(0);
      servo2.write(180);
      bothServosDone = false;
      digitalWrite(led3Pin, LOW);  // Turn off LED3
    }
  }

  // Check if Servo1 is moving
  if (servo1Moving) {
    if (millis() - lastServo1Move >= 2000) {
      // Move Servo1 by 30 degrees
      servo1Angle += 30;
      if (servo1Angle > 180) {
        servo1Angle = 180;  // Ensure it doesn't exceed 180
      }
      servo1.write(servo1Angle);

      // Check if Servo1 has reached its target position
      if (servo1Angle == 180) {
        servo1Moving = false;
        digitalWrite(led1Pin, LOW);  // Turn off LED1
      } else {
        digitalWrite(led1Pin, HIGH);  // LED1 is on while Servo1 is moving
      }

      lastServo1Move = millis();  // Update the last move time
    }
  }

  // Check if Servo2 is moving
  if (servo2Moving) {
    if (millis() - lastServo2Move >= 2000) {
      // Move Servo2 by -30 degrees
      servo2Angle -= 30;
      if (servo2Angle < 0) {
        servo2Angle = 0;  // Ensure it doesn't go below 0
      }
      servo2.write(servo2Angle);

      // Check if Servo2 has reached its target position
      if (servo2Angle == 0) {
        servo2Moving = false;
        digitalWrite(led2Pin, LOW);  // Turn off LED2
      } else {
        digitalWrite(led2Pin, HIGH);  // LED2 is on while Servo2 is moving
      }

      lastServo2Move = millis();  // Update the last move time
    }
  }

  // Start the cycle if both servos are done
  if (!bothServosDone && servo1Angle == 180 && servo2Angle == 0) {
    // Both servos have reached their target positions
    bothServosDone = true;
    digitalWrite(led3Pin, HIGH);  // Turn on LED3
    lastLed3On = millis();        // Record the time LED3 was turned on
  } else if (bothServosDone) {
    // LED3 has been on for 2 seconds, reset the cycle
    if (millis() - lastLed3On >= 2000) {
      // Reset servos to their initial positions
      servo1.write(0);
      servo2.write(180);
      bothServosDone = false;
      digitalWrite(led3Pin, LOW);  // Turn off LED3
    }
  }

  // Start Servo1 moving if not already moving
  if (!servo1Moving && !bothServosDone) {
    servo1Moving = true;
    digitalWrite(led1Pin, HIGH);  // LED1 is on while Servo1 is moving
    digitalWrite(led2Pin, LOW);   // LED2 is off
    lastServo1Move = millis();    // Update the last move time
  }

  // Start Servo2 moving if not already moving
  if (!servo2Moving && !bothServosDone && servo1Angle == 180) {
    servo2Moving = true;
    digitalWrite(led2Pin, HIGH);  // LED2 is on while Servo2 is moving
    digitalWrite(led1Pin, LOW);   // LED1 is off
    lastServo2Move = millis();    // Update the last move time
  }
}

