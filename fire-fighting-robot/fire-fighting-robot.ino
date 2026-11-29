#include <Servo.h>

// ===== MOTOR DRIVER PINS =====
#define enA 5
#define in1 6
#define in2 7
#define in3 8
#define in4 9
#define enB 3

// ===== SENSORS =====
#define leftSensor A0
#define rightSensor A1
#define midSensor A2

// ===== SERVO & PUMP =====
#define servoPin A4
#define pumpPin A5

Servo myServo;

// ===== SETTINGS =====
int speedVal = 150;
int threshold = 400;

// ===== MOTOR FUNCTIONS =====
void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void forward() {
  analogWrite(enA, speedVal);
  analogWrite(enB, speedVal);

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void left() {
  analogWrite(enA, speedVal);
  analogWrite(enB, speedVal);

  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void right() {
  analogWrite(enA, speedVal);
  analogWrite(enB, speedVal);

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

// ===== EXTINGUISH FIRE =====
void extinguish() {

  Serial.println("🔥 FIRE DETECTED");

  stopMotors();

  digitalWrite(pumpPin, HIGH);

  // Servo spray motion
  for (int pos = 70; pos <= 110; pos += 2) {
    myServo.write(pos);
    delay(20);
  }

  for (int pos = 110; pos >= 70; pos -= 2) {
    myServo.write(pos);
    delay(20);
  }

  digitalWrite(pumpPin, LOW);
}

// ===== SETUP =====
void setup() {

  Serial.begin(9600);

  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(pumpPin, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(90);

  stopMotors();
  digitalWrite(pumpPin, LOW);
}

// ===== LOOP =====
void loop() {

  int L = analogRead(leftSensor);
  int M = analogRead(midSensor);
  int R = analogRead(rightSensor);

  Serial.print("L:");
  Serial.print(L);
  Serial.print(" M:");
  Serial.print(M);
  Serial.print(" R:");
  Serial.println(R);

  if (L < threshold || M < threshold || R < threshold) {

    if (M < threshold) {
      extinguish();
    }
    else if (L < threshold) {
      left();
    }
    else if (R < threshold) {
      right();
    }

  }
  else {
    forward();
  }

  delay(50);
}
