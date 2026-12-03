// Arduino code for the described system

// LED control
const int LED1_PIN = 2;
const int LED2_PIN = 3;

// 7-segment display control
const int DS_PIN = 10;
const int SHCP_PIN = 9;
const int STCP_PIN = 8;
const int MR_PIN = 7;

// Servo control
const int SERVO1_PIN = 5;
const int SERVO2_PIN = 6;

// Setup
void setup() {
  // LED1 and LED2
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);

  // 74HC595
  pinMode(DS_PIN, INPUT);
  pinMode(SHCP_PIN, INPUT);
  pinMode(STCP_PIN, INPUT);
  pinMode(MR_PIN, INPUT);

  // Servo control
  pinMode(SERVO1_PIN, PWM);
  pinMode(SERVO2_PIN, PWM);

  // Initialize 74HC595
  digitalWrite(MR_PIN, HIGH); // Clear the shift register
  digitalWrite(SHCP_PIN, HIGH); // Shift data into the register
  digitalWrite(DS_PIN, HIGH); // Load data into the register

  // Set up the 7-segment display
  digitalWrite(sr1:Q0, 0);
  digitalWrite(sr1:Q1, 0);
  digitalWrite(sr1:Q2, 0);
  digitalWrite(sr1:Q3, 0);
  digitalWrite(sr1:Q4, 0);
  digitalWrite(sr1:Q5, 0);
  digitalWrite(sr1:Q6, 0);
}

// LED control: alternate on/off
void blinkLEDs() {
  static bool led1On = false;
  static bool led2On = false;

  if (led1On) {
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, LOW);
  } else {
    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, HIGH);
  }

  led1On = !led1On;
}

// 7-segment display control
void displaySevenSegment(int number) {
  // 7-segment display mapping
  const int SEGMENTS[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9
  };

  // Map the number to the segments
  int seg = SEGMENTS[number];

  // Set the corresponding segments
  digitalWrite(sr1:Q0, seg & 1);
  digitalWrite(sr1:Q1, seg & 2);
  digitalWrite(sr1:Q2, seg & 4);
  digitalWrite(sr1:Q3, seg & 8);
  digitalWrite(sr1:Q4, seg & 16);
  digitalWrite(sr1:Q5, seg & 32);
  digitalWrite(sr1:Q6, seg & 64);

  // Set the dot
  if (number == 0) {
    digitalWrite(sr1:Q0, 0);
    digitalWrite(sr1:Q1, 0);
    digitalWrite(sr1:Q2, 0);
    digitalWrite(sr1:Q3, 0);
    digitalWrite(sr1:Q4, 0);
    digitalWrite(sr1:Q5, 0);
    digitalWrite(sr1:Q6, 0);
  } else {
    digitalWrite(sr1:Q0, 1);
    digitalWrite(sr1:Q1, 1);
    digitalWrite(sr1:Q2, 1);
    digitalWrite(sr1:Q3, 1);
    digitalWrite(sr1:Q4, 1);
    digitalWrite(sr1:Q5, 1);
    digitalWrite(sr1:Q6, 1);
  }
}

// Servo control
void controlServos(int direction) {
  // Set direction
  if (direction == 1) {
    // Move servo1 from 0 to 180
    for (int i = 0; i <= 180; i += 10) {
      analogWrite(SERVO1_PIN, i);
      delay(10);
    }
    // Move back to 0
    for (int i = 180; i >= 0; i -= 10) {
      analogWrite(SERVO1_PIN, i);
      delay(10);
    }
  } else {
    // Move servo2 from 180 to 0
    for (int i = 180; i >= 0; i -= 10) {
      analogWrite(SERVO2_PIN, i);
      delay(10);
    }
    // Move back to 180
    for (int i = 0; i <= 180; i += 10) {
      analogWrite(SERVO2_PIN, i);
      delay(10);
    }
  }
}

// Main loop
void loop() {
  // LED control
  blinkLEDs();

  // 7-segment display
  int currentDisplay = 0;
  for (int i = 0; i < 10; i++) {
    currentDisplay = i;
    delay(2000);
    displaySevenSegment(currentDisplay);
  }

  // Servo control
  controlServos(1); // Move servo1 from 0 to 180
  delay(4000);
  controlServos(2); // Move servo2 from 180 to 0
  delay(4000);
}