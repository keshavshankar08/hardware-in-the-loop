void setup() {
  pinMode(2, INPUT_PULLUP);
  pinMode(3, OUTPUT);
  digitalWrite(3, HIGH);
}

void loop() {
  if (digitalRead(2) == LOW) {
    delay(10);
    digitalWrite(3, !digitalRead(3));
  }
}
