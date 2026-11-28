// Arduino code for LED bar graph controlled by potentiometer and button

// Define the pins
const int potPin = A3;     // Analog input for potentiometer
const int btnPin = 12;    // Button pin
const int bargraphPin = 0; // Anode pin for first LED

// LED configuration
const int ledCount = 10;   // 10 LEDs from A1 to A10
const int cathodePin[ledCount] = {C1, C2, C3, C4, C5, C6, C7, C8, C9, C10};

// LED anode pins
const int anodePin[ledCount] = {A1, A2, A3, A4, A5, A6, A7, A8, A9, A10};

// LED state (on/off)
int ledState[ledCount] = {0}; // 0 = off, 1 = on

// Potentiometer value
int potValue = 0;

// Button state
int btnState = 0;

// LED bar graph configuration
int barGraphValue = 0;

// Setup function
void setup() {
  // Initialize digital pins for buttons and LEDs
  pinMode(btnPin, INPUT_PULLUP);
  for (int i = 0; i < ledCount; i++) {
    pinMode(anodePin[i], OUTPUT);
    pinMode(cathodePin[i], OUTPUT);
  }

  // Initialize LED state to off
  for (int i = 0; i < ledCount; i++) {
    ledState[i] = 0;
  }

  // Initialize potentiometer
  potValue = 0;

  // Initialize button state
  btnState = 0;

  // Initialize bar graph value
  barGraphValue = 0;
}

// Loop function
void loop() {
  // Read potentiometer value
  potValue = analogRead(potPin);

  // Read button state
  btnState = digitalRead(btnPin);

  // Update LED state based on potentiometer value
  for (int i = 0; i < ledCount; i++) {
    if (potValue > i) {
      ledState[i] = 1;
    } else {
      ledState[i] = 0;
    }
  }

  // Update LED bar graph
  for (int i = 0; i < ledCount; i++) {
    if (ledState[i]) {
      digitalWrite(anodePin[i], HIGH);
      digitalWrite(cathodePin[i], LOW);
    } else {
      digitalWrite(anodePin[i], LOW);
      digitalWrite(cathodePin[i], HIGH);
    }
  }

  // Button press reversal
  if (btnState == 0) {
    // Reverse LED order
    for (int i = 0; i < ledCount; i++) {
      int temp = ledState[i];
      ledState[i] = ledState[ledCount - 1 - i];
      ledState[ledCount - 1 - i] = temp;
    }

    // Update LED bar graph
    for (int i = 0; i < ledCount; i++) {
      if (ledState[i]) {
        digitalWrite(anodePin[i], HIGH);
        digitalWrite(cathodePin[i], LOW);
      } else {
        digitalWrite(anodePin[i], LOW);
        digitalWrite(cathodePin[i], HIGH);
      }
    }
  }

  // Delay for smooth control
  delay(10);
}