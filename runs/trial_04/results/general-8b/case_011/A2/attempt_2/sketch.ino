// Define the pins for the 74HC595 shift register
#define DS_PIN 2  // Data (DS) pin connected to Arduino's A0
#define SHCP_PIN 3 // Shift Clock (SHCP) pin connected to Arduino's A1
#define STCP_PIN 4 // Storage Clock (STCP) pin connected to Arduino's A2

// Define the segments for the 7-segment display
// Segments are labeled as per the 7-segment display: A, B, C, D, E, F, G, DP
// The segments are connected to Q0 to Q7 of the shift register
// Q0 -> A, Q1 -> B, Q2 -> C, Q3 -> D, Q4 -> E, Q5 -> F, Q6 -> G, Q7 -> DP

// Segment patterns for the characters '0', 'A', 'P'
// For a common anode 7-segment display, segments are turned on by setting them to LOW
// The pattern is defined as a bitmask where each bit corresponds to a segment
// Bit 0: A, Bit 1: B, Bit 2: C, Bit 3: D, Bit 4: E, Bit 5: F, Bit 6: G, Bit 7: DP

// Pattern for '0' (A, B, C, D, E, F are on, G and DP are off)
// A=1, B=1, C=1, D=1, E=1, F=1, G=0, DP=0
// Bitmask: 0b11111100 (binary) = 252 (decimal)
const byte SEVSEG_0 = B11111100;

// Pattern for 'A' (A, B, D, E, F, G are on, C and DP are off)
// A=1, B=1, C=0, D=1, E=1, F=1, G=1, DP=0
// Bitmask: 0b11110110 (binary) = 254 (decimal)
const byte SEVSEG_A = B11110110;

// Pattern for 'P' (A, B, D, F, G are on, C, E, and DP are off)
// A=1, B=1, C=0, D=1, E=0, F=1, G=1, DP=0
// Bitmask: 0b11101100 (binary) = 236 (decimal)
const byte SEVSEG_P = B11101100;

// Function to send a byte to the 74HC595 shift register
void shiftOut(byte data) {
  // Shift the data out to the shift register
  for (int i = 0; i < 8; i++) {
    digitalWrite(DS_PIN, (data >> i) & 1); // Send from LSB to MSB
    digitalWrite(SHCP_PIN, LOW);
    digitalWrite(SHCP_PIN, HIGH);
  }
  // Latch the data to the output pins
  digitalWrite(STCP_PIN, LOW);
  digitalWrite(STCP_PIN, HIGH);
}

// Function to display a character on the 7-segment display
void displayChar(byte pattern) {
  shiftOut(pattern);
}

void setup() {
  // Set the shift register pins as outputs
  pinMode(DS_PIN, OUTPUT);
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);

  // Initialize the 7-segment display to be off
  // This is done by sending a pattern where all segments are off
  // For a common anode display, all segments are off by default
  // So we can skip this step, but to be safe, we can send a pattern where all segments are off
  // Bitmask: 0b00000000 (binary) = 0 (decimal)
  shiftOut(0);
}

void loop() {
  // Display '0' for 2 seconds
  displayChar(SEVSEG_0);
  delay(2000);

  // Display 'A' for 2 seconds
  displayChar(SEVSEG_A);
  delay(2000);

  // Display 'P' for 2 seconds
  displayChar(SEVSEG_P);
  delay(2000);
}
