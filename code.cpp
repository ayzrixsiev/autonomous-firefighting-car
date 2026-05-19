#include <Servo.h>

#define SENSOR_LEFT   A2
#define SENSOR_MID    A1
#define SENSOR_RIGHT  A0

#define ENA  5
#define ENB  9
#define IN1  7
#define IN2  8
#define IN3  4
#define IN4  3

#define SERVO_PIN     6
#define SERVO_LEFT    45
#define SERVO_RIGHT   135
#define SERVO_CENTER  90
#define SERVO_STEP    3
#define SERVO_DELAY   15

Servo nozzleServo;

int servoAngle = SERVO_CENTER;
int servoDir = 1;

#define RELAY_PIN 2

#define NO_FIRE_HIGH     100
#define NO_FIRE_LOW        5
#define FIRE_NEAR         25
#define FIRE_IDEAL_MIN    35
#define FIRE_IDEAL_MAX    50
#define FIRE_FAR          70

#define SPEED_FORWARD   255
#define SPEED_TURN      255

#define PUMP_DURATION   1000

unsigned long pumpStartTime = 0;
bool pumpRunning = false;

int pumpStartLeft  = 0;
int pumpStartMid   = 0;
int pumpStartRight = 0;

#define SENSOR_CHANGE_TOLERANCE 10

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  nozzleServo.attach(SERVO_PIN);
  nozzleServo.write(SERVO_CENTER);

  stopMotors();

  Serial.println("=== Fire Fighter Robot — Navigation Mode ===");
  Serial.println("--------------------------------------------");
}

void loop() {

  int leftVal  = analogRead(SENSOR_LEFT);
  int midVal   = analogRead(SENSOR_MID);
  int rightVal = analogRead(SENSOR_RIGHT);

  updatePump(leftVal, midVal, rightVal);

  Serial.print("L: ");
  Serial.print(leftVal);

  Serial.print("  M: ");
  Serial.print(midVal);

  Serial.print("  R: ");
  Serial.print(rightVal);

  Serial.print("  => ");

  if (leftVal > NO_FIRE_HIGH &&
      midVal > NO_FIRE_HIGH &&
      rightVal > NO_FIRE_HIGH) {

    stopMotors();
    stopPump();
    servoRest();

    Serial.println("NO FIRE (out of range) — STOPPED");
  }

  else if (leftVal < NO_FIRE_LOW &&
           midVal < NO_FIRE_LOW &&
           rightVal < NO_FIRE_LOW) {

    stopMotors();
    stopPump();
    servoRest();

    Serial.println("NO FIRE (ambient) — STOPPED");
  }

  else {

    bool fireCentered =
      (midVal <= leftVal && midVal <= rightVal);

    if (!fireCentered) {

      stopPump();
      servoRest();

      if (leftVal < rightVal) {

        turnLeft();

        Serial.println("TURNING LEFT (fire on left)");

      } else {

        turnRight();

        Serial.println("TURNING RIGHT (fire on right)");
      }
    }

    else {

      if (midVal > FIRE_FAR) {

        stopPump();
        servoRest();

        moveForward();

        Serial.print("FORWARD — fire far (mid=");
        Serial.print(midVal);
        Serial.println(")");

      }

      else if (midVal < FIRE_NEAR) {

        stopPump();
        servoRest();

        moveBackward();

        Serial.print("BACKWARD — too close (mid=");
        Serial.print(midVal);
        Serial.println(")");
      }

      else {

        stopMotors();

        startPump(leftVal, midVal, rightVal);

        servoSweep();

        Serial.print("SPRAYING — ideal range (mid=");
        Serial.print(midVal);

        Serial.print(")  pump=");
        Serial.print(pumpRunning ? "ON" : "OFF");

        Serial.print("  servo=");
        Serial.print(servoAngle);

        Serial.print("°  elapsed=");
        Serial.print(millis() - pumpStartTime);

        Serial.println("ms");
      }
    }
  }

  delay(150);
}

void servoSweep() {

  servoAngle += servoDir * SERVO_STEP;

  if (servoAngle >= SERVO_RIGHT) {
    servoAngle = SERVO_RIGHT;
    servoDir = -1;
  }

  if (servoAngle <= SERVO_LEFT) {
    servoAngle = SERVO_LEFT;
    servoDir = 1;
  }

  nozzleServo.write(servoAngle);
}

void servoRest() {

  servoAngle = SERVO_CENTER;
  servoDir = 1;

  nozzleServo.write(SERVO_CENTER);
}

void startPump(int l, int m, int r) {

  if (!pumpRunning) {

    pumpRunning = true;

    pumpStartTime = millis();

    pumpStartLeft  = l;
    pumpStartMid   = m;
    pumpStartRight = r;

    digitalWrite(RELAY_PIN, HIGH);

    Serial.println("  [PUMP STARTED]");
  }
}

void stopPump() {

  if (pumpRunning) {

    pumpRunning = false;

    digitalWrite(RELAY_PIN, LOW);

    Serial.println("  [PUMP STOPPED]");
  }
}

void updatePump(int l, int m, int r) {

  if (!pumpRunning) return;

  if (millis() - pumpStartTime >= PUMP_DURATION) {

    stopPump();

    Serial.println("  [PUMP OFF — 1s timeout]");

    return;
  }

  bool sensorsChanged =
    abs(l - pumpStartLeft)  > SENSOR_CHANGE_TOLERANCE ||
    abs(m - pumpStartMid)   > SENSOR_CHANGE_TOLERANCE ||
    abs(r - pumpStartRight) > SENSOR_CHANGE_TOLERANCE;

  if (sensorsChanged) {

    stopPump();

    Serial.println("  [PUMP OFF — sensor values changed]");
  }
}

void moveForward() {

  analogWrite(ENA, SPEED_FORWARD);
  analogWrite(ENB, SPEED_FORWARD);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void moveBackward() {

  analogWrite(ENA, SPEED_FORWARD);
  analogWrite(ENB, SPEED_FORWARD);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft() {

  analogWrite(ENA, SPEED_TURN);
  analogWrite(ENB, SPEED_TURN);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {

  analogWrite(ENA, SPEED_TURN);
  analogWrite(ENB, SPEED_TURN);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}