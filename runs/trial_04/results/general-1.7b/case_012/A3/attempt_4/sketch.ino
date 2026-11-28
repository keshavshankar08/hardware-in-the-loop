// Arduino sketch for 7-segment display control with button
// This code increments a counter by 3 on each button press,
// wraps around to 0, and displays the current count on a 7-segment display.

// Define the counter variable
int counter = 0;

// Define the button pin
#define BUTTON_PIN 2

// Define the LED pins for the 7-segment display
#define A_PIN 0
#define B_PIN 1
#define C_PIN 2
#define D_PIN 3
#define E_PIN 4
#define F_PIN 5
#define G_PIN 6
#define DP_PIN 7

// Define the 7-segment display pins
#define SEV_SEG_COM_PIN 0
#define SEV_SEG_A_PIN 1
#define SEV_SEG_B_PIN 2
#define SEV_SEG_C_PIN 3
#define SEV_SEG_D_PIN 4
#define SEV_SEG_E_PIN 5
#define SEV_SEG_F_PIN 6
#define SEV_SEG_G_PIN 7
#define SEV_SEG_DP_PIN 8

// Define the 74HC595 shift register pins
#define DS_PIN 0
#define SHCP_PIN 1
#define STCP_PIN 2
#define OE_PIN 3

// Define the 7-segment display common anode pins
#define COM_PIN 0

// Function to set the 7-segment display
void setDisplay(int number) {
    // Set the common anode pin to ground
    digitalWrite(COM_PIN, 0);
    
    // Set the segments based on the number
    if (number >= 0 && number <= 9) {
        // Set the segments for 0-9
        digitalWrite(A_PIN, (number >= 0 && number <= 2) ? 1 : 0);
        digitalWrite(B_PIN, (number >= 3 && number <= 4) ? 1 : 0);
        digitalWrite(C_PIN, (number >= 5 && number <= 6) ? 1 : 0);
        digitalWrite(D_PIN, (number >= 7 && number <= 8) ? 1 : 0);
        digitalWrite(E_PIN, (number >= 9 && number <= 10) ? 1 : 0);
        digitalWrite(F_PIN, (number >= 11 && number <= 12) ? 1 : 0);
        digitalWrite(G_PIN, (number >= 13 && number <= 14) ? 1 : 0);
    } else {
        // All segments off
        digitalWrite(A_PIN, 0);
        digitalWrite(B_PIN, 0);
        digitalWrite(C_PIN, 0);
        digitalWrite(D_PIN, 0);
        digitalWrite(E_PIN, 0);
        digitalWrite(F_PIN, 0);
        digitalWrite(G_PIN, 0);
    }
    
    // Turn on the DP pin
    digitalWrite(DP_PIN, (number >= 0 && number <= 9) ? 1 : 0);
}

// Function to handle button press
void handleButton() {
    // Increment the counter by 3
    counter += 3;
    
    // Wrap around to 0
    if (counter > 9) {
        counter = 0;
    }
    
    // Update the display
    setDisplay(counter);
}

void setup() {
    // Initialize the 74HC595 shift register
    // Set the data pin, clock pin, and load pin
    digitalWrite(DS_PIN, 0);
    digitalWrite(SHCP_PIN, 0);
    digitalWrite(STCP_PIN, 0);
    
    // Set the common anode pin to VCC
    digitalWrite(COM_PIN, 1);
    
    // Initialize the display
    setDisplay(0);
    
    // Set up the button
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    digitalWrite(BUTTON_PIN, HIGH);
}

void loop() {
    // Check if the button is pressed
    if (digitalRead(BUTTON_PIN) == LOW) {
        // Debounce
        delay(15);
        // Increment the counter
        counter += 3;
        
        // Wrap around
        if (counter > 9) {
            counter = 0;
        }
        
        // Update the display
        setDisplay(counter);
    }
}
