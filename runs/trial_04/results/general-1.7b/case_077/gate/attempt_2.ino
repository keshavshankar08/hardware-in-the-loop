// Arduino code for the described system

// Define pin connections
#define BTN_PIN 2
#define SERVO1_PIN 3
#define SERVO2_PIN 4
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

// Define the servo PWM pins
#define SERVO1_PWM_PIN 5
#define SERVO2_PWM_PIN 6

// Define the 7-segment display common anode pins
#define COM1_PIN 7
#define COM2_PIN 8

// Define the 7-segment display DP pin
#define DP_PIN 13

// Constants
const int MAX_DISPLAY = 9;

// Variables
int displayNumber = 0;
int lastButtonState = 0;

// Function to update the 7-segment display
void updateDisplay() {
    // Set the segments based on the display number
    if (displayNumber == 0) {
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 0);
        digitalWrite(C_PIN, 0);
        digitalWrite(D_PIN, 0);
        digitalWrite(E_PIN, 0);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 1) {
        digitalWrite(A_PIN, 1);
        digitalWrite(B_PIN, 0);
        digitalWrite(C_PIN, 0);
        digitalWrite(D_PIN, 0);
        digitalWrite(E_PIN, 0);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 2) {
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 0);
        digitalWrite(D_PIN, 0);
        digitalWrite(E_PIN, 0);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 3) {
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 0);
        digitalWrite(E_PIN, 0);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 4) {
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 1);
        digitalWrite(E_PIN, 0);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 5) {
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 1);
        digitalWrite(E_PIN, 1);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 6) {
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 1);
        digitalWrite(E_PIN, 1);
        digitalWrite(F_PIN, 1);
        digitalWrite(G_PIN, 0);
    } else if (displayNumber == 7) {
        digitalWrite(A_PIN, 1);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 1);
        digitalWrite(E_PIN, 1);
        digitalWrite(F_PIN, 1);
        digitalWrite(G_PIN, 1);
    } else if (displayNumber == 8) {
        digitalWrite(A_PIN, 1);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 1);
        digitalWrite(E_PIN, 1);
        digitalWrite(F_PIN, 1);
        digitalWrite(G_PIN, 1);
    } else if (displayNumber == 9) {
        digitalWrite(A_PIN, 1);
        digitalWrite(B_PIN, 1);
        digitalWrite(C_PIN, 1);
        digitalWrite(D_PIN, 1);
        digitalWrite(E_PIN, 1);
        digitalWrite(F_PIN, 1);
        digitalWrite(G_PIN, 1);
    }
}

// Function to update the servos
void updateServos() {
    // Check if the number is even or odd
    if (displayNumber % 2 == 0) {
        // Set servos to 0°
        analogWrite(SERVO1_PIN, 0);
        analogWrite(SERVO2_PIN, 0);
    } else {
        // Set servos to 90°
        analogWrite(SERVO1_PIN, 255);
        analogWrite(SERVO2_PIN, 255);
    }
}

// Function to handle button press
void handleButton() {
    // Check if the button is pressed
    if (digitalRead(BTN_PIN) == 0) {
        // Increment the display number
        displayNumber++;
        // If it exceeds 9, reset to 0
        if (displayNumber > MAX_DISPLAY) {
            displayNumber = 0;
        }
        // Update the display
        updateDisplay();
        // Update the servos
        updateServos();
    }
}

void setup() {
    // Set up the digital pins
    pinMode(BTN_PIN, INPUT_PULLUP);
    pinMode(SERVO1_PIN, PWM);
    pinMode(SERVO2_PIN, PWM);
    pinMode(SEVSEG_PIN, OUTPUT);

    // Set up the shift register
    pinMode(DS_PIN, OUTPUT);
    pinMode(SHCP_PIN, OUTPUT);
    pinMode(STCP_PIN, OUTPUT);
    pinMode(OE_PIN, INPUT);

    // Set up the 7-segment display
    digitalWrite(COM1_PIN, 0);
    digitalWrite(COM2_PIN, 0);
    digitalWrite(DP_PIN, 0);

    // Initialize the shift register
    digitalWrite(OE_PIN, HIGH);
    digitalWrite(MR_PIN, HIGH);

    // Initialize the 7-segment display
    digitalWrite(A_PIN, 0);
    digitalWrite(B_PIN, 0);
    digitalWrite(C_PIN, 0);
    digitalWrite(D_PIN, 0);
    digitalWrite(E_PIN, 0);
    digitalWrite(F_PIN, 0);
    digitalWrite(G_PIN, 0);

    // Initialize the servos to 0°
    analogWrite(SERVO1_PIN, 0);
    analogWrite(SERVO2_PIN, 0);

    // Initialize the display to 0
    displayNumber = 0;
    updateDisplay();
}

void loop() {
    // Check if the button is pressed
    if (digitalRead(BTN_PIN) == 0) {
        // Increment the display number
        displayNumber++;
        // If it exceeds 9, reset to 0
        if (displayNumber > MAX_DISPLAY) {
            displayNumber = 0;
        }
        // Update the display
        updateDisplay();
        // Update the servos
        updateServos();
    }

    // Delay to prevent rapid button presses
    delay(10);
}