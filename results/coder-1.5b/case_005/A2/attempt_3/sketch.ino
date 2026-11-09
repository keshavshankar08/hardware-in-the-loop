// Define the pin for the LED
const int ledPin = 3;

// Define the pin for the button
const int buttonPin = 2;

// Initialize the LED state
bool ledState = LOW;

// Debounce variables
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // Debounce delay in milliseconds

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
    // Check if the button has been pressed for at least the debounce delay
    if ((millis() - lastDebounceTime) > debounceDelay) {
      // Toggle the LED state
      ledState = !ledState;
      
      // Turn the LED on if it's off, turn it off if it's on
      digitalWrite(ledPin, ledState);
      
      // Update the last debounce time
      lastDebounceTime = millis();
    }
  }
}
