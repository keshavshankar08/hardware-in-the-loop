// Define the pin for the LED
const int ledPin = 3;

// Define the pin for the button
const int buttonPin = 2;

// Initialize the LED state
bool ledState = LOW;

void setup() {
  // Set the LED pin as an output
  pinMode(ledPin, OUTPUT);
  
  // Set the button pin as an input with internal pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Initialize the LED state
  ledState = LOW;
}

void loop() {
  // Read the state of the button
  int buttonState = digitalRead(buttonPin);
  
  // If the button is pressed
  if (buttonState == LOW) {
    // Wait for a short delay to ensure the button is fully pressed
    delay(10);
    
    // Toggle the LED state
    ledState = !ledState;
    
    // Turn the LED on if it's off, turn it off if it's on
    digitalWrite(ledPin, ledState);
  }
}