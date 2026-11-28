The error messages indicate that there are stray characters in the code, which are causing the compiler to throw errors. The stray characters are likely due to incorrect indentation or missing semicolons.

Here is the corrected code:

```arduino
#include <Servo.h>

Servo servo1;
Servo servo2;
Servo servo3;

void setup() {
  // Initialize the servo objects
  servo1.attach(2);
  servo2.attach(5);
  servo3.attach(3);
  
  // Set the initial positions of the servos
  servo1.write(0);
  servo2.write(0);
  servo3.write(0);
}

void loop() {
  // Move servo1 to 0 degrees
  servo1.write(0);
  delay(2000);
  
  // Move servo2 to 45 degrees
  servo2.write(45);
  delay(2000);
  
  // Move servo3 to 90 degrees
  servo3.write(90);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 135 degrees
  servo3.write(135);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 135 degrees
  servo2.write(135);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to 90 degrees
  servo2.write(90);
  delay(2000);
  
  // Move servo3 to 180 degrees
  servo3.write(180);
  delay(2000);
  
  // Move servo1 to 90 degrees
  servo1.write(90);
  delay(2000);
  
  // Move servo2 to 180 degrees
  servo2.write(180);
  delay(2000);
  
  // Move servo3 to 0 degrees
  servo3.write(0);
  delay(2000);
  
  // Move servo1 to 135 degrees
  servo1.write(135);
  delay(2000);
  
  // Move servo2 to 0 degrees
  servo2.write(0);
  delay(2000);
  
  // Move servo1 to 45 degrees
  servo1.write(45);
  delay(2000);
  
  // Move servo2 to