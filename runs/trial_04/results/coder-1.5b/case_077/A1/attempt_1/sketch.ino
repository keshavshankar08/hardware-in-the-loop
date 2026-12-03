#include <Servo.h>

Servo servo1;
Servo servo2;
int btn1Pin = 2;
int btn1State = 0;
int btn1LastState = 0;
int number = 0;

void setup() {
  // Initialize the serial communication
  Serial.begin(9600);
  
  // Initialize the servo motors
  servo1.attach(3);
  servo2.attach(4);
  
  // Initialize the button
  pinMode(btn1Pin, INPUT_PULLUP);
  
  // Set the initial state of the 7-segment display
  displayNumber(0);
}

void loop() {
  // Read the state of the button
  btn1State = digitalRead(btn1Pin);
  
  // Check if the button was pressed
  if (btn1State != btn1LastState && btn1State == LOW) {
    // Increment the number
    number++;
    
    // Check if the number exceeds 9
    if (number > 9) {
      number = 0;
    }
    
    // Display the updated number
    displayNumber(number);
    
    // Update the servo positions
    updateServos(number);
    
    // Update the last state of the button
    btn1LastState = btn1State;
  }
}

void displayNumber(int num) {
  // Define the segments for each digit
  const int segments[10] = {
    B0011111, // 0
    B0000011, // 1
    B0011001, // 2
    B0010011, // 3
    B0011101, // 4
    B0000111, // 5
    B0011011, // 6
    B0000000, // 7
    B0011111, // 8
    B0011011  // 9
  };
  
  // Define the positions of the segments
  const int positions[10] = {
    B0000000, // 0
    B0000001, // 1
    B0000011, // 2
    B0000111, // 3
    B0001111, // 4
    B0010011, // 5
    B0011011, // 6
    B0000000, // 7
    B0011111, // 8
    B0011011  // 9
  };
  
  // Clear the 7-segment display
  for (int i = 0; i < 7; i++) {
    digitalWrite(i, LOW);
  }
  
  // Display the current number
  for (int i = 0; i < 4; i++) {
    int digit = number % 10;
    digitalWrite(positions[digit], HIGH);
    number /= 10;
  }
}

void updateServos(int num) {
  if (num % 2 == 0) {
    servo1.write(0);
    servo2.write(0);
  } else {
    servo1.write(90);
    servo2.write(90);
  }
}
