// Arduino sketch to control LED brightness using two potentiometers
// LED1 is controlled based on pot1 (brightness) and pot2 (threshold)

// Define the LED pin
#define LED_PIN 0

// Define the analog input pins for the potentiometers
#define POT1_PIN 3
#define POT2_PIN 4

void setup() {
  // Initialize digital pins for LED
  pinMode(LED_PIN, OUTPUT);
  
  // Initialize analog input pins for potentiometers
  pinMode(POT1_PIN, INPUT);
  pinMode(POT2_PIN, INPUT);
  
  // Set LED to off initially
  digitalWrite(LED_PIN, 0);
}

void loop() {
  // Read the values from the potentiometers
  int pot1Value = analogRead(POT1_PIN);
  int pot2Value = analogRead(POT2_PIN);
  
  // Determine if LED should be on
  if (pot1Value > pot2Value) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}
