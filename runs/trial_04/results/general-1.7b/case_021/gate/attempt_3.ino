// Define the servos
Servo servo1;
Servo servo2;
Servo servo3;

// Define the sequence of movements
const int sequenceLength = 7;

// Define the positions for each step
const int positions[] = {
    0, 0, 0, // Step 1
    0, 45, 90, // Step 2
    45, 90, 135, // Step 3
    90, 135, 180, // Step 4
    135, 180, 0, // Step 5
    180, 0, 45, // Step 6
};

// Define the delay between steps
const int delayBetweenSteps = 2000; // 2 seconds

void setup() {
    // Initialize servos to 0 degrees
    servo1.write(0);
    servo2.write(0);
    servo3.write(0);
    
    // Set up the initial state
    // (This is not part of the sequence, but just for initial position)
    // The servos are already at 0 degrees in setup
}

void loop() {
    // Step through the sequence
    for (int i = 0; i < sequenceLength; i++) {
        // Move the servos to the current position
        for (int j = 0; j < 3; j++) {
            if (j == 0) {
                servo1.write(positions[i]);
            } else if (j == 1) {
                servo2.write(positions[i]);
            } else {
                servo3.write(positions[i]);
            }
        }
        
        // Delay between steps
        delay(delayBetweenSteps);
    }
}