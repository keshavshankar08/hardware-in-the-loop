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
  // Initialize: All even-numbered LEDs (A2, A4, A6, A8, A10) lit
  // These are mapped to even indices (0, 2, 4, 6, 8)
  for (int i = 0; i < 10; i += 2) {
    digitalWrite(ledPins[i], LOW); // Turn on even-numbered LEDs
  }
  delay(2000); // Wait for 2 seconds

  // Turn off even-numbered LEDs and turn on odd-numbered LEDs
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) {
      digitalWrite(ledPins[i], HIGH); // Turn off even-numbered LEDs
    } else {
      digitalWrite(ledPins[i], LOW);  // Turn on odd-numbered LEDs
    }
  }
  delay(2000); // Wait for 2 seconds

  // Turn off odd-numbered LEDs and turn on even-numbered LEDs
  for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) {
      digitalWrite(ledPins[i], LOW); // Turn on even-numbered LEDs
    } else {
      digitalWrite(ledPins[i], HIGH); // Turn off odd-numbered LEDs
    }
  }
  delay(2000); // Wait for 2 seconds
}
