int evenPins[] = {3, 5, 7, 9, 11};
int oddPins[] = {2, 4, 6, 8, 10};
void setup() {
  for(int i = 0; i < 5; i++) {
    pinMode(evenPins[i], OUTPUT);
    pinMode(oddPins[i], OUTPUT);
  }
}
void loop() {
  for(int i = 0; i < 5; i++) {
    digitalWrite(evenPins[i], HIGH);
  }
  delay(2000); 
  for(int i = 0; i < 5; i++) {
    digitalWrite(evenPins[i], LOW);
    digitalWrite(oddPins[i], HIGH);
  }
  delay(2000); 
  for(int i = 0; i < 5; i++) {
    digitalWrite(oddPins[i], LOW);
  }
}
