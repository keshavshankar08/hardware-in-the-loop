#include <Servo.h>

// Define the servos
Servo servo1;
Servo servo2;

// Define the LEDs
#define LED1_PIN A0
#define LED2_PIN A1
#define LED3_PIN A2

// Define the pins for the LEDs
#define LED1_GND_PIN 4
#define LED1_A_PIN 5
#define LED2_GND_PIN 6
#define LED2_A_PIN 7
#define LED3_GND_PIN 8
#define LED3_A_PIN 9

// Define the pins for the servos
#define SERVO1_PWM_PIN 2
#define SERVO2_PWM_PIN 3

// Define the initial positions
const int SERVO1_INIT_POS = 0;
const int SERVO2_INIT_POS = 180;

// Define the target positions
const int SERVO1_TARGET_POS = 180;
const int SERVO2_TARGET_POS = 0;

// Define the movement intervals
const int MOVEMENT_INTERVAL = 2000; // 20 seconds

// Define the LED states
boolean led1_state = false;
boolean led2_state = false;
boolean led3_state = false;

void setup() {
  // Initialize the servos
  servo1.write(SERVO1_INIT_POS);
  servo2.write(SERVO2_INIT_POS);

  // Initialize the LEDs
  digitalWrite(LED1_GND_PIN, HIGH);
  digitalWrite(LED1_A_PIN, LOW);
  digitalWrite(LED2_GND_PIN, HIGH);
  digitalWrite(LED2_A_PIN, LOW);
  digitalWrite(LED3_GND_PIN, HIGH);
  digitalWrite(LED3_A_PIN, LOW);
}

void loop() {
  // Handle servo1 movement
  if (servo1.position() < SERVO1_TARGET_POS) {
    // Move servo1 up
    servo1.write(SERVO1_TARGET_POS);
    delay(MOVEMENT_INTERVAL);
    // Turn off LED1
    digitalWrite(LED1_GND_PIN, HIGH);
    digitalWrite(LED1_A_PIN, LOW);
    // Delay before moving to next position
    delay(2000);
  } else {
    // Move servo1 down
    servo1.write(SERVO1_INIT_POS);
    delay(MOVEMENT_INTERVAL);
    // Turn on LED1
    digitalWrite(LED1_GND_PIN, LOW);
    digitalWrite(LED1_A_PIN, HIGH);
    // Delay before moving to next position
    delay(2000);
  }

  // Handle servo2 movement
  if (servo2.position() > SERVO2_TARGET_POS) {
    // Move servo2 down
    servo2.write(SERVO2_TARGET_POS);
    delay(MOVEMENT_INTERVAL);
    // Turn off LED2
    digitalWrite(LED2_GND_PIN, HIGH);
    digitalWrite(LED2_A_PIN, LOW);
    // Delay before moving to next position
    delay(2000);
  } else {
    // Move servo2 up
    servo2.write(SERVO2_TARGET_POS);
    delay(MOVEMENT_INTERVAL);
    // Turn on LED2
    digitalWrite(LED2_GND_PIN, LOW);
    digitalWrite(LED2_A_PIN, HIGH);
    // Delay before moving to next position
    delay(2000);
  }

  // Check if both servos are at target positions
  if (servo1.position() == SERVO1_TARGET_POS && servo2.position() == SERVO2_TARGET_POS) {
    // Turn on LED3
    digitalWrite(LED3_GND_PIN, LOW);
    digitalWrite(LED3_A_PIN, HIGH);
    // Delay before resetting
    delay(2000);
  }

  // Reset servos and LEDs
  servo1.write(SERVO1_INIT_POS);
  servo2.write(SERVO2_INIT_POS);
  digitalWrite(LED1_GND_PIN, HIGH);
  digitalWrite(LED1_A_PIN, LOW);
  digitalWrite(LED2_GND_PIN, HIGH);
  digitalWrite(LED2_A_PIN, LOW);
  digitalWrite(LED3_GND_PIN, HIGH);
  digitalWrite(LED3_A_PIN, LOW);
}