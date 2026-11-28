// Define the pins for the LEDs
const int led1Pin = 2;
const int led2Pin = 3;

void setup() {
  // Initialize the LED pins as outputs
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  
  // Turn off both LEDs initially
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);
}

void loop() {
  // Turn on LED1 after 5 seconds
  delay(5000);
  digitalWrite(led1Pin, HIGH);
  
  // Turn on LED2 after another 5 seconds (total 10 seconds)
  delay(5000);
  digitalWrite(led2Pin, HIGH);
  
  // Turn off both LEDs after another 5 seconds (total 15 seconds)
  delay(5000);
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);
  
  // Wait for 5 seconds before repeating the sequence
  delay(5000);
}
