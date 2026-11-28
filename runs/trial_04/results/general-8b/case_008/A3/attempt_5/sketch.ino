// LED Bar Graph Alternating Even and Odd Positions
// Arduino Mega Code

// Define pins for the LED bar graph
// Anode (A1 to A10) connected to digital pins 2 to 11
// Cathode (C1 to C10) connected to GND.1 (ground)

// Initialize LED pins
int ledPins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

void setup() {
  // Initialize all LED pins as outputs
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH); // Turn off LEDs initially
  }
}

void loop() {
  // Initialize: All even positions (A2, A4, A6, A8, A10) lit
  // Even positions correspond to digital pins 3, 5, 7, 9, 11 (odd indices)
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 1) { // i = 1, 3, 5, 7, 9 (odd index) = even positions
      digitalWrite(ledPins[i], LOW); // Turn on even positions
    } else {
      digitalWrite(ledPins[i], HIGH); // Turn off odd positions
    }
  }
  delay(2000); // Wait for 2 seconds

  // Turn off even positions and turn on odd positions
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 1) { // i = 1, 3, 5, 7, 9 (odd index) = even positions
      digitalWrite(ledPins[i], HIGH); // Turn off even positions
    } else {
      digitalWrite(ledPins[i], LOW); // Turn on odd positions
    }
  }
  delay(2000); // Wait for 2 seconds

  // Turn off odd positions and turn on even positions
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 1) { // i = 1, 3, 5, 7, 9 (odd index) = even positions
      digitalWrite(ledPins[i], LOW); // Turn on even positions
    } else {
      digitalWrite(ledPins[i], HIGH); // Turn off odd positions
    }
  }
  delay(2000); // Wait for 2 seconds
}
