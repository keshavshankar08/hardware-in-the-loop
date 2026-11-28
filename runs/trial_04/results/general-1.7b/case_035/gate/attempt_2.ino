// Arduino code to control two 7-segment displays using shift registers and a potentiometer

// Define the pins for the shift registers
#define DS_PIN 0
#define SHCP_PIN 1
#define STCP_PIN 2
#define OE_PIN 3

// Define the pins for the 7-segment displays
#define SEVSEG1_A_PIN 4
#define SEVSEG1_B_PIN 5
#define SEVSEG1_C_PIN 6
#define SEVSEG1_D_PIN 7
#define SEVSEG1_E_PIN 8
#define SEVSEG1_F_PIN 9
#define SEVSEG1_G_PIN 10
#define SEVSEG1_DP_PIN 11

#define SEVSEG2_A_PIN 12
#define SEVSEG2_B_PIN 13
#define SEVSEG2_C_PIN 14
#define SEVSEG2_D_PIN 15
#define SEVSEG2_E_PIN 16
#define SEVSEG2_F_PIN 17
#define SEVSEG2_G_PIN 18
#define SEVSEG2_DP_PIN 19

// Define the pins for the potentiometer
#define POT_PIN 3

// Constants for the 7-segment display
const int SEVSEG_DISPLAY_COUNT = 8; // 8 segments per display

// Function to set the 7-segment display
void setSevenSegment(int seg, int value) {
    // Set the common anode pin
    if (seg == 1) {
        digitalWrite(SEVSEG1_COM_PIN, 0);
    } else {
        digitalWrite(SEVSEG2_COM_PIN, 0);
    }

    // Set the segments
    if (value & 1) {
        digitalWrite(SEVSEG1_A_PIN, 1);
        digitalWrite(SEVSEG1_B_PIN, 1);
        digitalWrite(SEVSEG1_C_PIN, 1);
        digitalWrite(SEVSEG1_D_PIN, 1);
        digitalWrite(SEVSEG1_E_PIN, 1);
        digitalWrite(SEVSEG1_F_PIN, 1);
        digitalWrite(SEVSEG1_G_PIN, 1);
        digitalWrite(SEVSEG1_DP_PIN, 1);
    } else {
        digitalWrite(SEVSEG1_A_PIN, 0);
        digitalWrite(SEVSEG1_B_PIN, 0);
        digitalWrite(SEVSEG1_C_PIN, 0);
        digitalWrite(SEVSEG1_D_PIN, 0);
        digitalWrite(SEVSEG1_E_PIN, 0);
        digitalWrite(SEVSEG1_F_PIN, 0);
        digitalWrite(SEVSEG1_G_PIN, 0);
        digitalWrite(SEVSEG1_DP_PIN, 0);
    }
}

// Function to update the 7-segment displays
void updateDisplays(int value) {
    // Map the value to 0-99
    int tens = value / 10;
    int units = value % 10;

    // Set the tens digit
    setSevenSegment(1, tens);

    // Set the units digit
    setSevenSegment(2, units);
}

// Main loop
void setup() {
    // Initialize the potentiometer
    analogWrite(POT_PIN, 0);

    // Set up the shift registers
    digitalWrite(DS_PIN, 0);
    digitalWrite(SHCP_PIN, 0);
    digitalWrite(STCP_PIN, 0);
    digitalWrite(OE_PIN, 0);

    // Set up the 7-segment displays
    digitalWrite(SEVSEG1_COM_PIN, 1);
    digitalWrite(SEVSEG2_COM_PIN, 1);

    // Set the initial display to "00"
    updateDisplays(0);
}

// Main loop
void loop() {
    // Read the potentiometer value
    int potValue = analogRead(POT_PIN);

    // Map the potentiometer value to 0-99
    int mappedValue = map(potValue, 0, 1023, 0, 100);

    // Update the displays
    updateDisplays(mappedValue);
}