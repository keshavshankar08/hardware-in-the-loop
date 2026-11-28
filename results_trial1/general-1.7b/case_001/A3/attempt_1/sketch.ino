// Arduino code for controlling two LEDs in the described sequence

// Define the pins
#define LED1_PIN 2
#define LED2_PIN 3

// Setup function
void setup() {
  // Initialize digital pins as output
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  
  // Turn off both LEDs initially
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
}

// Loop function
void loop() {
  // Step 1: Turn on LED1 after 5 seconds
  delay(5000);
  digitalWrite(LED1_PIN, HIGH);
  
  // Step 2: Turn on LED2 after another 5 seconds (total 10s)
  delay(5000);
  digitalWrite(LED2_PIN, HIGH);
  
  // Step 3: Turn off both LEDs after another 5 seconds (total 15s)
  delay(5000);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  
  // Step 4: Repeat the sequence after 5 seconds
  delay(5000);
}
