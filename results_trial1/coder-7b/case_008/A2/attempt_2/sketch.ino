void setup() {
  // Initialize all LED pins as outputs
  for (int i = 2; i <= 11; i++) {
    pinMode(i, OUTPUT);
  }
}

void loop() {
  // Turn on LEDs in even positions
  for (int i = 2; i <= 11; i += 2) {
    digitalWrite(i, HIGH);
  }
  delay(2000); // Wait for 2 seconds

  // Turn off LEDs in even positions
  for (int i = 2; i <= 11; i += 2) {
    digitalWrite(i, LOW);
  }

  // Turn on LEDs in odd positions
  for (int i = 3; i <= 10; i += 2) {
    digitalWrite(i, HIGH);
  }
  delay(2000); // Wait for 2 seconds

  // Turn off LEDs in odd positions
  for (int i = 3; i <= 10; i += 2) {
    digitalWrite(i, LOW);
  }
}
