// Define pins for shift registers
#define SR1_DATA  A0
#define SR1_CLOCK A1
#define SR1_LATCH A2

#define SR2_DATA  A3  // SR2's DS pin is connected to SR1's Q7S
#define SR2_CLOCK A1  // SR2's SHCP is connected to SR1's SHCP
#define SR2_LATCH A2  // SR2's STCP is connected to SR1's STCP

// Segment mapping for sevseg1 (connected to sr1)
// Q0 -> A, Q1 -> B, Q2 -> C, Q3 -> D, Q4 -> E, Q5 -> F, Q6 -> G, Q7 -> DP
// For common anode, segments are turned ON (0) to light up

// Segment mapping for sevseg2 (connected to sr2)
// Q0 -> A, Q1 -> B, Q2 -> C, Q3 -> D, Q4 -> E, Q5 -> F, Q6 -> G, Q7 -> DP

// Segment patterns for digits 0-9 (common anode)
// 0 = all segments ON except DP
// 1 = segments B and C ON
// 2 = segments A, B, G, E, D ON
// etc.
const byte digitPatterns[10] = {
  B00000001, // 0 (all segments ON except DP)
  B00000110, // 1 (segments B and C ON)
  B00101101, // 2 (segments A, B, G, E, D ON)
  B00111101, // 3 (segments A, B, G, C, D ON)
  B00010100, // 4 (segments F, G, B, C ON)
  B01011100, // 5 (segments A, F, G, C, D ON)
  B01111100, // 6 (segments A, F, G, C, D, E ON)
  B01100100, // 7 (segments A, B, C ON)
  B00000000, // 8 (all segments ON)
  B00100100  // 9 (segments A, B, C, D, F ON)
};

// Function to display a digit on a 7-segment display
void displayDigit(byte digit, byte srDataPin, byte srClockPin, byte srLatchPin) {
  // Ensure the digit is within 0-9
  if (digit > 9) digit = 9;
  
  // Set the segment pattern for the digit
  byte pattern = digitPatterns[digit];
  
  // Shift the pattern to the shift register
  shiftOut(srDataPin, srClockPin, MSBFIRST, pattern);
  
  // Latch the data to the output pins
  digitalWrite(srLatchPin, HIGH);
  digitalWrite(srLatchPin, LOW);
}

// Function to update both 7-segment displays
void updateDisplays(int value) {
  // Ensure the value is within 0-99
  if (value < 0) value = 0;
  if (value > 99) value = 99;
  
  // Extract tens and units digits
  int tens = value / 10;
  int units = value % 10;
  
  // Display the tens digit on sevseg1 (connected to sr1)
  displayDigit(tens, SR1_DATA, SR1_CLOCK, SR1_LATCH);
  
  // Display the units digit on sevseg2 (connected to sr2)
  displayDigit(units, SR2_DATA, SR2_CLOCK, SR2_LATCH);
}

void setup() {
  // Set shift register pins as outputs
  pinMode(SR1_DATA, OUTPUT);
  pinMode(SR1_CLOCK, OUTPUT);
  pinMode(SR1_LATCH, OUTPUT);
  
  pinMode(SR2_DATA, OUTPUT);
  pinMode(SR2_CLOCK, OUTPUT);
  pinMode(SR2_LATCH, OUTPUT);
  
  // Initialize displays to show "00"
  updateDisplays(0);
}

void loop() {
  // Read the potentiometer value
  int potValue = analogRead(A3); // A3 is connected to pot1:SIG
  
  // Map the potentiometer value to 0-99
  int mappedValue = map(potValue, 0, 1023, 0, 99);
  
  // Update the 7-segment displays
  updateDisplays(mappedValue);
  
  // Small delay to avoid rapid updates
  delay(100); // Increased delay to reduce flickering
}
