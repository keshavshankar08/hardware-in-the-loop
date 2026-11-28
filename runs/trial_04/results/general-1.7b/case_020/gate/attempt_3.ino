// Servo control
#define SERVO_PIN 6

void setup() {
  // Initialize servo pin
  pinMode(SERVO_PIN, OUTPUT);
}

void loop() {
  // Move forward
  for (int pos = 0; pos <= 180; pos += 10) {
    servo1.write(pos);
    delay(2000);
  }

  // Hold at 180°
  for (int pos = 180; pos >= 0; pos -= 10) {
    servo1.write(pos);
    delay(2000);
  }
}