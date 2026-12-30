#include <AFMotor.h>
#include <NewPing.h>
#include <Servo.h>

#define trigPin A0
#define echoPin A1

const int maxDistance = 100;
const int serLoT      = 7;
const int leftIR      = 22;
const int rightIR     = 24;
const int LED         = 53;

int pos      = 0;
int rightVal = 0;
int leftVal  = 0;

NewPing sonar(trigPin, echoPin, maxDistance);

AF_DCMotor Mot1(1, MOTOR12_1KHZ);
AF_DCMotor Mot2(2, MOTOR12_1KHZ);
AF_DCMotor Mot3(3, MOTOR34_1KHZ);
AF_DCMotor Mot4(4, MOTOR34_1KHZ);

Servo servo;

void stopMotors() {
  Mot1.setSpeed(0);
  Mot2.setSpeed(0);
  Mot3.setSpeed(0);
  Mot4.setSpeed(0);
  Mot1.run(RELEASE);
  Mot2.run(RELEASE);
  Mot3.run(RELEASE);
  Mot4.run(RELEASE);
}

void setup() {
  Serial.begin(9600);
  servo.attach(10);

  pinMode(leftIR,  INPUT);
  pinMode(rightIR, INPUT);
  pinMode(LED,     OUTPUT);
  digitalWrite(LED, LOW);

  Mot1.setSpeed(180);
  Mot2.setSpeed(180);
  Mot3.setSpeed(180);
  Mot4.setSpeed(180);

  // Boot centering sweep
  for (pos = 90; pos <= 180; pos += 1) {
    servo.write(pos);
    delay(serLoT);
  }
  for (pos = 180; pos >= 0; pos -= 1) {
    servo.write(pos);
    delay(serLoT);
  }
  for (pos = 0; pos <= 90; pos += 1) {
    servo.write(pos);
    delay(serLoT);
  }
}

void loop() {
  delay(50);
  unsigned int distance = sonar.ping_cm();

  rightVal = digitalRead(rightIR);
  leftVal  = digitalRead(leftIR);

  Serial.print(F("Distance: ")); Serial.print(distance);
  Serial.print(F(" cm | Right: ")); Serial.print(rightVal);
  Serial.print(F(" | Left: ")); Serial.println(leftVal);

  if ((rightVal == 0) && (distance >= 5 && distance <= 30) && (leftVal == 0)) {
    // Move forward toward target
    digitalWrite(LED, LOW);
    Mot1.setSpeed(200);
    Mot2.setSpeed(200);
    Mot3.setSpeed(200);
    Mot4.setSpeed(200);
    Mot1.run(FORWARD);
    Mot2.run(FORWARD);
    Mot3.run(FORWARD);
    Mot4.run(FORWARD);

  } else if ((rightVal == 0) && (leftVal == 1)) {
    // Turn right
    digitalWrite(LED, LOW);
    Mot1.setSpeed(200);
    Mot2.setSpeed(200);
    Mot3.setSpeed(190);
    Mot4.setSpeed(190);
    Mot1.run(FORWARD);
    Mot2.run(FORWARD);
    Mot3.run(BACKWARD);
    Mot4.run(BACKWARD);

  } else if ((rightVal == 1) && (leftVal == 0)) {
    // Turn left
    digitalWrite(LED, LOW);
    Mot1.setSpeed(190);
    Mot2.setSpeed(190);
    Mot3.setSpeed(200);
    Mot4.setSpeed(200);
    Mot1.run(BACKWARD);
    Mot2.run(BACKWARD);
    Mot3.run(FORWARD);
    Mot4.run(FORWARD);

  } else if (distance >= 1 && distance < 5) {
    // Too close — stop and light alert LED
    stopMotors();
    digitalWrite(LED, HIGH);

  } else if (rightVal == 1 && leftVal == 1) {
    // Both side IR sensors triggered — stop and light alert LED
    stopMotors();
    digitalWrite(LED, HIGH);

  } else {
    // Target out of range (distance == 0 or > 30) — safe stop
    stopMotors();
    digitalWrite(LED, LOW);
  }
}
