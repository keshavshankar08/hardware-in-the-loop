// Define the pins
const int buttonPin = 2; // Button connected to digital pin 2
const int ledPin = 3;    // LED connected to digital pin 3

// Variable to store the button state
int buttonState = 0;     // Variable to store the last button state
int lastButtonState = 0; // Variable to store the previous button state

// Variable to store the LED state
bool ledState = true;    // LED is initially on

// Variable to store the last time the button was pressed
unsigned long lastDebounceTime = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 150;   // the debounce time; increase if the button jumps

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
  int reading = digitalRead(buttonPin);
  
  // Check if the button state has changed
  if (reading != lastButtonState) {
    // Reset the debounce timer
    lastDebounceTime = millis();
  }
  
  // If it's been more than the debounce delay since the last button state change
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // If the button state has changed
    if (reading != buttonState) {
      buttonState = reading;
      
      // If the button is pressed
      if (buttonState == LOW) {
        // Toggle the LED state
        ledState = !ledState;
        
        // Turn the LED on or off
        digitalWrite(ledPin, ledState);
      }
    }
  }
  
  // Save the reading for next time through the loop
  lastButtonState = reading;
}
