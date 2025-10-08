#include <Servo.h>        // Include Servo Library
#include <NewPing.h>      // Include Newping Library

const int LeftMotorForward = 4;
const int LeftMotorBackward = 5;
const int RightMotorForward = 6;
const int RightMotorBackward = 7;

#define TRIGGER_PIN  A1  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define ECHO_PIN     A2  // Arduino pin tied to echo pin on the ultrasonic sensor.
#define MAX_DISTANCE 250 // Maximum distance we want to ping for (in centimeters).

Servo servo_motor;  
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

boolean goesForward = false;
int distance = 100;

unsigned long cycleStart = 0;   // track cycle start
const unsigned long runTime = 10000;   // 10 sec run
const unsigned long stopTime = 20000;  // 20 sec stop
const unsigned long cycleTime = runTime + stopTime;  // total = 30 sec

void setup()
{
  pinMode(RightMotorForward, OUTPUT);
  pinMode(LeftMotorForward, OUTPUT);
  pinMode(LeftMotorBackward, OUTPUT);
  pinMode(RightMotorBackward, OUTPUT);
  
  servo_motor.attach(10);   
  servo_motor.write(115);   
  delay(2000);              

  distance = readPing();    
  delay(100);               
}

void loop()
{  
  unsigned long elapsed = (millis() - cycleStart) % cycleTime;

  if (elapsed < runTime) {
    // --- Active Run for 10 sec (obstacle avoidance) ---
    int distanceRight = 0;
    int distanceLeft = 0;

    if (distance <= 50) {
      moveStop();
      delay(300);
      moveBackward();
      delay(1000);
      moveStop();
      delay(300);
      distanceRight = lookRight();
      delay(500);
      distanceLeft = lookLeft();
      delay(500);

      if (distanceRight >= distanceLeft) {
        turnRight();
        delay(600);
        moveStop();
      } else {
        turnLeft();
        delay(600);
        moveStop();
      }
    } else {
      moveForward(); 
    }

    distance = readPing();

  } else {
    // --- Stop for next 20 sec ---
    moveStop();
  }
}

// --- Sensor and Motor Functions ---
int lookRight() {  
  servo_motor.write(50);
  delay(400);
  int d = readPing();
  delay(100);
  servo_motor.write(115);
  return d;
}

int lookLeft() {
  servo_motor.write(180);
  delay(400);
  int d = readPing();
  delay(100);
  servo_motor.write(115);
  return d;
}

int readPing() {
  delay(50);                 
  int cm = sonar.ping_cm();   
  if (cm == 0) cm = 250;
  return cm;
}

void moveStop() {
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(LeftMotorBackward, LOW);
}

void moveForward() {
  digitalWrite(RightMotorForward, HIGH);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorForward, HIGH);
  digitalWrite(LeftMotorBackward, LOW);
}

void moveBackward() {
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(RightMotorBackward, HIGH);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(LeftMotorBackward, HIGH);
}

void turnRight() {
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(RightMotorBackward, HIGH);
  digitalWrite(LeftMotorForward, HIGH);
  digitalWrite(LeftMotorBackward, LOW);
}

void turnLeft() {
  digitalWrite(RightMotorForward, HIGH);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(LeftMotorBackward, HIGH);
}
