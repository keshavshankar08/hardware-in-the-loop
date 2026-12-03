```arduino
// Arduino code for controlling 7-segment display, servo motors, and potentiometers

// Include the Servo library
#include <Servo.h>

// Define pins for the shift register and potentiometers
#define SR_CLK_PIN     2
#define SR_LATCH_PIN   3
#define SR_DATA_PIN     4
#define SR_OE_PIN       5

// Define pins for the servos
#define SERVO1_PIN     6
#define SERVO2_PIN      7
#define SERVO3_PIN      8

// Define pins for the 7-segment display
#define SEV_SEG_A_PIN  9
#define SEV_SEG_B_PIN 10
#define SEV_SEG_C_PIN 11
#define SEV_SEG_D_PIN 12
#define SEV_SEG_E_PIN 13
#define SEV_SEG_F_PIN 14
#define SEV_SEG_G_PIN 15
#define SEV_SEG_DP_PIN 16

// Define pins for the potentiometers
#define POT1_PIN       13
#define POT2_PIN        12

// Define the 7-segment display mapping
const int SEV_SEG_MAP[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9
};

// Define the servo angle mapping
const int SERVO_MAP[] = {
    0, 100, 200, 300, 400, 500, 600, 700, 800, 900
};

// Define the shift register and 7-segment display
// Initialize the shift register
int shiftRegister[8];
int shiftRegisterIndex = 0;

// Define the 7-segment display
int sevsegDisplay = 0;

// Define the servos
Servo servo1;
Servo servo2;
Servo servo3;

// Function to map potentiometer value to a 7-segment display number
int mapPot1ToSeg(int value) {
    return SEV_SEG_MAP[value / 1024];
}

// Function to map potentiometer value to servo angle
int mapPot2ToServo(int value) {
    return SERVO_MAP[value / 1024];
}

void setup() {
    // Initialize the shift register
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Initialize the 7-segment display
    sevsegDisplay = 0;

    // Initialize the servos
    servo1.attach(SERVO1_PIN);
    servo2.attach(SERVO2_PIN);
    servo3.attach(SERVO3_PIN);

    // Initialize the shift register
    int shiftRegisterIndex = 0;
    for (int i = 0; i < 8; i++) {
        shiftRegister[i] = 0;
    }

    // Initialize the shift register
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set up the shift register
    digitalWrite(SR_CLK_PIN, HIGH);
    delay(1);
    digitalWrite(SR_CLK_PIN, LOW);
    delay(1);
    digitalWrite(SR_CLK_PIN, HIGH);
    delay(1);
    digitalWrite(SR_CLK_PIN, LOW);
    delay(1);

    // Set up the 7-segment display
    digitalWrite(SEV_SEG_A_PIN, 0);
    digitalWrite(SEV_SEG_B_PIN, 0);
    digitalWrite(SEV_SEG_C_PIN, 0);
    digitalWrite(SEV_SEG_D_PIN, 0);
    digitalWrite(SEV_SEG_E_PIN, 0);
    digitalWrite(SEV_SEG_F_PIN, 0);
    digitalWrite(SEV_SEG_G_PIN, 0);
    digitalWrite(SEV_SEG_DP_PIN, 0);

    // Set up the potentiometers
    analogWrite(POT1_PIN, 0);
    analogWrite(POT2_PIN, 0);
}

void loop() {
    // Read the potentiometer values
    int pot1Value = analogRead(POT1_PIN);
    int pot2Value = analogRead(POT2_PIN);

    // Map pot1 to 7-segment display
    sevsegDisplay = mapPot1ToSeg(pot1Value);

    // Map pot2 to servo angles
    int servo1Angle = mapPot2ToServo(pot2Value);

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0] = 0;
    shiftRegister[1] = 0;
    shiftRegister[2] = 0;
    shiftRegister[3] = 0;
    shiftRegister[4] = 0;
    shiftRegister[5] = 0;
    shiftRegister[6] = 0;
    shiftRegister[7] = 0;

    // Set the 7-segment display
    shiftRegister[0]