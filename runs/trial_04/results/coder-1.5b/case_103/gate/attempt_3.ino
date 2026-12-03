#include <Servo.h>

Servo servo1;
Servo servo2;

void setup() {
  // Initialize the servo objects
  servo1.attach(4);
  servo2.attach(5);
  
  // Set the initial positions of the servos
  servo1.write(0);
  servo2.write(180);
  
  // Declare sevseg1 as a global variable
  sevseg1 = 0;
}

void loop() {
  // Blink the LEDs
  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  delay(2000);
  digitalWrite(2, LOW);
  digitalWrite(3, HIGH);
  delay(2000);
  
  // Count from 0 to 9 on the 7-segment display
  for (int i = 0; i <= 9; i++) {
    // Display the current number
    displayNumber(i);
    delay(2000);
  }
  
  // Sweep the servos
  sweepServos();
}

void displayNumber(int number) {
  // Define the positions of the segments for each number
  const int segments[10][7] = {
    {1, 1, 1, 1, 1, 1, 0}, // 0
    {0, 1, 1, 0, 0, 1, 0}, // 1
    {1, 1, 0, 1, 0, 1, 1}, // 2
    {1, 1, 0, 1, 1, 0, 1}, // 3
    {0, 1, 1, 1, 0, 1, 0}, // 4
    {1, 0, 1, 1, 0, 1, 1}, // 5
    {1, 0, 1, 1, 1, 0, 1}, // 6
    {1, 1, 1, 0, 0, 0, 0}, // 7
    {1, 1, 1, 1, 1, 1, 1}, // 8
    {1, 1, 1, 1, 0, 1, 1}  // 9
  };
  
  // Set the segments based on the current number
  for (int i = 0; i < 7; i++) {
    digitalWrite(sevseg1[i], segments[number][i]);
  }
}

void sweepServos() {
  // Sweep the first servo
  for (int i = 0; i <= 180; i++) {
    servo1.write(i);
    delay(400);
  }
  for (int i = 180; i >= 0; i--) {
    servo1.write(i);
    delay(400);
  }
  
  // Sweep the second servo
  for (int i = 180; i >= 0; i--) {
    servo2.write(i);
    delay(400);
  }
  for (int i = 0; i <= 180; i++) {
    servo2.write(i);
    delay(400);
  }
}