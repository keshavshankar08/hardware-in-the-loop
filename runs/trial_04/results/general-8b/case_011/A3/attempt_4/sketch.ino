// Define the pins for the 74HC595 shift register
#define DS_PIN 54  // Data (DS) pin connected to Arduino's A0 (pin 54)
#define SHCP_PIN 55 // Shift Clock (SHCP) pin connected to Arduino's A1 (pin 55)
#define STCP_PIN 56 // Storage Clock (STCP) pin connected to Arduino's A2 (pin 56)

// Segment patterns for the characters '0', 'A', 'P'
// For a common anode 7-segment display, segments are turned on by setting them to LOW
// Bit 0: A, Bit 1: B, Bit 2: C, Bit 3: D, Bit 4: E, Bit 5: F, Bit 6: G, Bit 7: DP

// Pattern for '0' (A, B, C, D, E, F are on, G and DP are off)
const byte SEVSEG_0 = B11111100; // 252

// Pattern for 'A' (A, B, D, E, F, G are on, C and DP are off)
const byte SEVSEG_A = B11110110; // 254

// Pattern for 'P' (A, B, D, F, G are on, C, E, and DP are off)
const byte SEVSEG_P = B11101100; // 236

// Function to send a byte to the 74HC595 shift register
void shiftOut(byte data) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(DS_PIN, (data >> (7 - i)) & 1);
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
  // Send a pattern where all segments are off (0b00000000 = 0)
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
