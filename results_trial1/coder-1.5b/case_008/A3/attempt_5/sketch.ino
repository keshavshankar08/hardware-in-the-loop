#include <Servo.h>

Servo servo1;  // Create a servo object for the first LED
Servo servo2;  // Create a servo object for the second LED
Servo servo3;  // Create a servo object for the third LED
Servo servo4;  // Create a servo object for the fourth LED
Servo servo5;  // Create a servo object for the fifth LED
Servo servo6;  // Create a servo object for the sixth LED
Servo servo7;  // Create a servo object for the seventh LED
Servo servo8;  // Create a servo object for the eighth LED
Servo servo9;  // Create a servo object for the ninth LED
Servo servo10; // Create a servo object for the tenth LED

void setup() {
  // Initialize the servo objects
  servo1.attach(2);  // Attach the servo to pin 2
  servo2.attach(3);  // Attach the servo to pin 3
  servo3.attach(4);  // Attach the servo to pin 4
  servo4.attach(5);  // Attach the servo to pin 5
  servo5.attach(6);  // Attach the servo to pin 6
  servo6.attach(7);  // Attach the servo to pin 7
  servo7.attach(8);  // Attach the servo to pin 8
  servo8.attach(9);  // Attach the servo to pin 9
  servo9.attach(10); // Attach the servo to pin 10
  servo10.attach(11); // Attach the servo to pin 11

  // Set the initial position of the servos
  servo1.write(0);  // Set the position of the first servo to 0 degrees
  servo2.write(0);  // Set the position of the second servo to 0 degrees
  servo3.write(0);  // Set the position of the third servo to 0 degrees
  servo4.write(0);  // Set the position of the fourth servo to 0 degrees
  servo5.write(0);  // Set the position of the fifth servo to 0 degrees
  servo6.write(0);  // Set the position of the sixth servo to 0 degrees
  servo7.write(0);  // Set the position of the seventh servo to 0 degrees
  servo8.write(0);  // Set the position of the eighth servo to 0 degrees
  servo9.write(0);  // Set the position of the ninth servo to 0 degrees
  servo10.write(0); // Set the position of the tenth servo to 0 degrees
}

void loop() {
  // Delay for 2 seconds
  delay(2000);

  // Determine the position of the LEDs
  int position = (analogRead(A0) + analogRead(A2) + analogRead(A4) + analogRead(A6) + analogRead(A8) + analogRead(A10)) / 6;

  // Turn off the LEDs in the even positions
  if (position % 2 == 0) {
    servo1.write(0);  // Set the position of the first servo to 0 degrees
    servo3.write(0);  // Set the position of the third servo to 0 degrees
    servo5.write(0);  // Set the position of the fifth servo to 0 degrees
    servo7.write(0);  // Set the position of the seventh servo to 0 degrees
    servo9.write(0);  // Set the position of the ninth servo to 0 degrees
    servo10.write(0); // Set the position of the tenth servo to 0 degrees
  } else {
    servo1.write(180); // Set the position of the first servo to 180 degrees
    servo3.write(180); // Set the position of the third servo to 180 degrees
    servo5.write(180); // Set the position of the fifth servo to 180 degrees
    servo7.write(180); // Set the position of the seventh servo to 180 degrees
    servo9.write(180); // Set the position of the ninth servo to 180 degrees
    servo10.write(180); // Set the position of the tenth servo to 180 degrees
  }

  // Delay for 2 seconds
  delay(2000);
}
