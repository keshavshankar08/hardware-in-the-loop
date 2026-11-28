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

void setup() {
  // Initialize the LED pins as outputs
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(led3Pin, OUTPUT);

  // Initialize the servo pins
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Set initial positions for servos
  servo1.write(0);
  servo2.write(180);

  // Turn off LEDs
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);
  digitalWrite(led3Pin, LOW);
}

void loop() {
  // Move servo1 from 0 to 180 degrees
  for (int angle = 0; angle <= 180; angle += 30) {
    servo1.write(angle);
    digitalWrite(led1Pin, HIGH); // Turn on LED1
    delay(2000); // Wait for 2 seconds
    digitalWrite(led1Pin, LOW); // Turn off LED1
  }

  // Move servo2 from 180 to 0 degrees
  for (int angle = 180; angle >= 0; angle -= 30) {
    servo2.write(angle);
    digitalWrite(led2Pin, HIGH); // Turn on LED2
    delay(2000); // Wait for 2 seconds
    digitalWrite(led2Pin, LOW); // Turn off LED2
  }

  // Turn on LED3 when both servos reach their target positions
  digitalWrite(led3Pin, HIGH);
  delay(2000); // Wait for 2 seconds
  digitalWrite(led3Pin, LOW);

  // Reset servos to initial positions
  servo1.write(0);
  servo2.write(180);

  // Wait for 2 seconds before starting the cycle again
  delay(2000);
}
