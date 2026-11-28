// LED Bar Graph Alternating Even and Odd Positions
// Arduino Mega Code

// Define pins for the LED bar graph
// Anode (A1 to A10) connected to digital pins 2 to 11
// Cathode (C1 to C10) connected to GND.1 (ground)

// Initialize LED pins
int ledPins[] = {11, 10, 9, 8, 7, 6, 5, 4, 3, 2}; // Reversed mapping

void setup() {
  // Initialize all LED pins as outputs
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH); // Turn off LEDs initially
  }
}

void loop() {
  // Initialize: All even positions (A2, A4, A6, A8, A10) lit
  // Even positions correspond to digital pins 3, 5, 7, 9, 11
  // Wait for 2 seconds
  delay(2000);
  
  // Turn off even positions and turn on odd positions
  for (int i = 0; i < 10; i++) {
    // Even positions: index 1, 3, 5, 7, 9 (digital pins 3, 5, 7, 9, 11)
    if (i % 2 == 1) {
      digitalWrite(ledPins[i], HIGH); // Turn on odd positions
    } else {
      digitalWrite(ledPins[i], LOW);  // Turn off even positions
    }
  }
  
  // Wait for 2 seconds
  delay(2000);
  
  // Turn off odd positions and turn on even positions
  for (int i = 0; i < 10; i++) {
    // Even positions: index 1, 3, 5, 7, 9 (digital pins 3, 5, 7, 9, 11)
    if (i % 2 == 1) {
      digitalWrite(ledPins[i], LOW); // Turn off odd positions
    } else {
      digitalWrite(ledPins[i], HIGH); // Turn on even positions
    }
  }
  
  // Wait for 2 seconds
  delay(2000);
}
