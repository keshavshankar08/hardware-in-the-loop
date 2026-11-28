void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(10); // Debounce delay
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
  }
}