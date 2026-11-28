// Arduino code for 7-segment display control with buttons and LED

// Define the pins
#define LED_PIN 4
#define BTN1_PIN 2
#define BTN2_PIN 3
#define SEVSEG_PIN 5

// Define the 7-segment display pins
#define A_PIN 6
#define B_PIN 7
#define C_PIN 8
#define D_PIN 9
#define E_PIN 10
#define F_PIN 11
#define G_PIN 12
#define DP_PIN 13

// Define the shift register pins
#define DS_PIN 10
#define SHCP_PIN 9
#define STCP_PIN 8

// Define the output pins for the 7-segment display
#define Q0_PIN 5
#define Q1_PIN 6
#define Q2_PIN 7
#define Q3_PIN 8
#define Q4_PIN 9
#define Q5_PIN 10
#define Q6_PIN 11

// Define the LED pin
#define LED_PIN 4

// Initialize variables
int displayNumber = 0;
int ledState = 0;

void setup() {
  // Set up the digital pins for buttons
  pinMode(BTN1_PIN, INPUT_PULLUP);
  pinMode(BTN2_PIN, INPUT_PULLUP);

  // Set up the shift register
  pinMode(DS_PIN, OUTPUT);
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);

  // Set up the 7-segment display
  pinMode(A_PIN, OUTPUT);
  pinMode(B_PIN, OUTPUT);
  pinMode(C_PIN, OUTPUT);
  pinMode(D_PIN, OUTPUT);
  pinMode(E_PIN, OUTPUT);
  pinMode(F_PIN, OUTPUT);
  pinMode(G_PIN, OUTPUT);
  pinMode(DP_PIN, OUTPUT);

  // Set up the LED pin
  pinMode(LED_PIN, OUTPUT);

  // Initialize the display
  displayNumber = 0;
  updateDisplay();
}

void loop() {
  // Check for button presses
  if (digitalRead(BTN1_PIN) == 0) {
    delay(10); // Debounce
    incrementDisplay();
  }

  if (digitalRead(BTN2_PIN) == 0) {
    delay(10); // Debounce
    decrementDisplay();
  }

  // Update the LED state
  if (displayNumber % 2 == 0) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  // Update the 7-segment display
  updateDisplay();
}

// Update the 7-segment display
void updateDisplay() {
  // Set the common anode pins
  digitalWrite(SEVSEG1_COM1_PIN, 0);
  digitalWrite(SEVSEG1_COM2_PIN, 0);

  // Set the segment pins
  digitalWrite(A_PIN, (displayNumber / 10) == 0 ? 0 : 1);
  digitalWrite(B_PIN, (displayNumber / 10) == 0 ? 0 : 1);
  digitalWrite(C_PIN, (displayNumber / 10) == 0 ? 0 : 1);
  digitalWrite(D_PIN, (displayNumber / 10) == 0 ? 0 : 1);
  digitalWrite(E_PIN, (displayNumber / 10) == 0 ? 0 : 1);
  digitalWrite(F_PIN, (displayNumber / 10) == 0 ? 0 : 1);
  digitalWrite(G_PIN, (displayNumber / 10) == 0 ? 0 : 1);

  // Set the DP pin
  digitalWrite(DP_PIN, (displayNumber % 10) == 0 ? 0 : 1);
}

// Increment the display number
void incrementDisplay() {
  displayNumber = (displayNumber + 1) % 10;
}

// Decrement the display number
void decrementDisplay() {
  displayNumber = (displayNumber - 1) % 10;
}