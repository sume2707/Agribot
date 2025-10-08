#define IN1 D1  // Motor 1 - L298N Input 1
#define IN2 D2  // Motor 1 - L298N Input 2
#define ENA D0  // Motor 1 - Enable pin

#define IN3 D3  // Motor 2 - L298N Input 3
#define IN4 D4  // Motor 2 - L298N Input 4
#define ENB D5  // Motor 2 - Enable pin

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Stop both motors initially
  stopMotor1();
  stopMotor2();

  // Full speed for both motors
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);

  // First startup delay (10s)
  delay(10000);
}

void loop() {
  // 1. Forward rotation (both motors) - 3s
  moveForwardMotor1();
  moveForwardMotor2();
  delay(3000);

  // 2. Stop - 5s
  stopMotor1();
  stopMotor2();
  delay(14000);

  // 3. Backward rotation (both motors) - 3s
  moveBackwardMotor1();
  moveBackwardMotor2();
  delay(3000);

  // 4. Stop - 10s
  stopMotor1();
  stopMotor2();
  delay(10000);

  // 🔁 Loop repeats forever
}

// ---------- Motor 1 Controls ----------
void moveForwardMotor1() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void moveBackwardMotor1() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void stopMotor1() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

// ---------- Motor 2 Controls ----------
void moveForwardMotor2() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackwardMotor2() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotor2() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
