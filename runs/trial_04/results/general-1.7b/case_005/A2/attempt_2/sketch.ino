void setup() {
  // Set the button pin as input (with pull-up)
  pinMode(2, INPUT_PULLUP);
  // Set the LED pin as output
  pinMode(3, OUTPUT);
  // Initialize LED to "on" state
  digitalWrite(3, HIGH);
}

void loop() {
  // Read the button state
  if (digitalRead(2) == LOW) {
    // Debounce delay
    delay(10);
    // Toggle the LED
    digitalWrite(3, !digitalRead(3));
  }
}
