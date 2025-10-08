#include <Servo.h>

Servo seedServo;       // create servo object
int servoPin = 9;      // servo connected to pin 9

// Servo angles
int closePos = 0;      // closed position (adjust if needed)
int openPos = 10;      // open position (adjust if needed)

void setup() {
  seedServo.attach(servoPin);
  seedServo.write(closePos);   // start in closed position
  delay(1000);                 // wait 1 second before starting
}

void loop() {
  // Open servo (drop seed)
  seedServo.write(openPos);
  delay(500);   // keep it open for half a second (adjust if needed)

  // Close servo
  seedServo.write(closePos);

  // Wait for 20 seconds before next cycle
  delay(20000);  
}
