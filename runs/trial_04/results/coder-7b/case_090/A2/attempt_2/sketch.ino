#include <Servo.h>

// Define the pins for the LEDs and servos
const int led1Pin = 2;
const int led2Pin = 3;
const int led3Pin = 4;
const int servo1Pin = 5;
const int servo2Pin = 6;

// Create servo objects
Servo servo1;
Servo servo2;

// Variables to keep track of the current angle and the time
int servo1Angle = 0;
int servo2Angle = 180;
unsigned long previousMillis = 0;
const long interval = 2000; // 2 seconds

void setup() {
  // Initialize the LED pins as outputs
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(led3Pin, OUTPUT);

  // Initialize the servo pins
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Set initial positions for servos
  servo1.write(servo1Angle);
  servo2.write(servo2Angle);

  // Turn off LEDs
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);
  digitalWrite(led3Pin, LOW);
}

void loop() {
  unsigned long currentMillis = millis();

  // Move servo1 from 0 to 180 degrees
  if (servo1Angle < 180) {
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      servo1Angle += 30;
      servo1.write(servo1Angle);
      digitalWrite(led1Pin, HIGH); // Turn on LED1
    }
  } else {
    digitalWrite(led1Pin, LOW); // Turn off LED1
  }

  // Move servo2 from 180 to 0 degrees
  if (servo2Angle > 0) {
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      servo2Angle -= 30;
      servo2.write(servo2Angle);
      digitalWrite(led2Pin, HIGH); // Turn on LED2
    }
  } else {
    digitalWrite(led2Pin, LOW); // Turn off LED2
  }

  // Check if both servos have reached their target positions
  if (servo1Angle == 180 && servo2Angle == 0) {
    digitalWrite(led3Pin, HIGH); // Turn on LED3
    delay(2000); // Wait for 2 seconds
    digitalWrite(led3Pin, LOW); // Turn off LED3

    // Reset servos to initial positions
    servo1Angle = 0;
    servo2Angle = 180;
    servo1.write(servo1Angle);
    servo2.write(servo2Angle);
  }
}
