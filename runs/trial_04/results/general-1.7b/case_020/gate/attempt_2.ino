// LED pin
#define LED_PIN 3

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Turn on LED when at 0°
}