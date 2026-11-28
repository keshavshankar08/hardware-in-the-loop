// Define the pins
#define BUTTON_PIN 2
#define LED_PIN 3

void setup() {
  // Set the button pin as input
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  // Set the LED pin as output
  pinMode(LED_PIN, OUTPUT);
  // Initialize the LED to "on" state
  digitalWrite(LED_PIN, HIGH);
}

void loop() {
  // Read the button state
  if (digitalRead(BUTTON_PIN) == LOW) {
    // Debounce delay
    delay(10);
    // Toggle the LED
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
  }
}
