#include <Servo.h>

// Create a Servo object
Servo servo1;

// Define the positions in microseconds (pulse width)
// Standard servo pulse width range: 500-2500 microseconds (0-180 degrees)
unsigned int pulseWidths[] = {
  540, 558, 576, 594, 612, 630, 648, 666, 684, 702,
  720, 738, 756, 774, 792, 810, 828, 846, 864, 882, 900, 918, 936, 954, 972, 990, 1008, 1026, 1044, 1062, 1080, 1098, 1116, 1134, 1152, 1170, 1188, 1206, 1224, 1242, 1260, 1278, 1296, 1314, 1332, 1350, 1368, 1386, 1404, 1422, 1440, 1458, 1476, 1494, 1512, 1530, 1548, 1566, 1584, 1602, 1620, 1638, 1656, 1674, 1692, 1710, 1728, 1746, 1764, 1782, 1800
};

// Index to track the current position
int index = 0;

void setup() {
  // Attach the servo to the PWM pin (pin 2)
  servo1.attach(2);
  
  // Set the initial position to 0 degrees (540 microseconds)
  servo1.writeMicroseconds(540);
  delay(2000); // Wait for 2 seconds to stabilize
}

void loop() {
  // Move from 0 to 180 degrees
  for (int i = 0; i < 18; i++) {
    servo1.writeMicroseconds(pulseWidths[i]);
    delay(2000); // Hold each position for 2 seconds
  }

  // Move from 180 to 0 degrees
  for (int i = 17; i >= 0; i--) {
    servo1.writeMicroseconds(pulseWidths[i]);
    delay(2000); // Hold each position for 2 seconds
  }
}
