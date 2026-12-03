#include <Arduino.h>
#line 1 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_001/case_001.ino"
// LED Control Sequence for Arduino Mega

// Define LED pins based on the connections
// led1 is connected to pin 2 (PWM)
// led2 is connected to pin 3 (PWM)
#define LED1_PIN 2
#define LED2_PIN 3

// Initialize LED states
bool led1State = false;
bool led2State = false;

// Function to set LED state
#line 14 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_001/case_001.ino"
void setLED(int pin, bool state);
#line 18 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_001/case_001.ino"
void setup();
#line 28 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_001/case_001.ino"
void loop();
#line 14 "/Users/neil/hardware-in-the-loop-new/runs/trial_04/logs/workspace/case_001/case_001.ino"
void setLED(int pin, bool state) {
  digitalWrite(pin, state ? HIGH : LOW);
}

void setup() {
  // Set LED pins as output
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);

  // Initialize LEDs to off (as per initialization rule)
  setLED(LED1_PIN, false);
  setLED(LED2_PIN, false);
}

void loop() {
  // Wait for 5 seconds (LED1 turns on)
  delay(5000);
  setLED(LED1_PIN, true);

  // Wait for another 5 seconds (LED2 turns on)
  delay(5000);
  setLED(LED2_PIN, true);

  // Wait for another 5 seconds (both LEDs turn off)
  delay(5000);
  setLED(LED1_PIN, false);
  setLED(LED2_PIN, false);

  // Wait for 5 seconds before repeating the sequence
  delay(5000);
}

