// Define the pins
const int buttonPin = 2; // Button connected to digital pin 2
const int ledPin = 3;    // LED connected to digital pin 3

// Variable to store the button state
int buttonState = 0;     // Variable to store the last button state

// Variable to store the LED state
bool ledState = true;    // LED is initially on

void setup() {
  // Initialize the button pin as an input with an internal pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Initialize the LED pin as an output
  pinMode(ledPin, OUTPUT);
  
  // Turn the LED on
  digitalWrite(ledPin, ledState);
}

void loop() {
  // Read the state of the button
  buttonState = digitalRead(buttonPin);
  
  // Check if the button is pressed
  if (buttonState == LOW) {
    // Wait for the button to be released (debounce)
    delay(150);
    
    // Read the button state again to ensure it is still pressed
    buttonState = digitalRead(buttonPin);
    
    // If the button is still pressed, toggle the LED state
    if (buttonState == LOW) {
      ledState = !ledState;
      
      // Turn the LED on or off
      digitalWrite(ledPin, ledState);
    }
  }
}
