// Right motor : 1 2,Right motor  5,6
#include <Arduino.h>
float P, I, D;
int error;
int previousError;

float kp = 14.2;
float ki = 0.011;
float kd = 0.8;

float output;
int integral = 0;
int derivative;

int irReadings[4];

// Left motor
int LeftForward = 1;
int LeftBackward = 2; // 1, 2
int LeftpwmPin = 9;
int LeftnewSpeed;
int LeftSpeed = 100;

// Right motor
int RightForward = 5;
int RightBackward = 6; // 5, 6
int RightpwmPin = 10;
int RightnewSpeed;
int RightSpeed = 100;

////////////////////////////////////////////////////

void calculateError() {

  // Sensors from left to right:
  // 13, 11, 12, 2

  // Error positions: -3, -1, 1, 3

  if (irReadings[0] == 1 &&
      irReadings[1] == 0 &&
      irReadings[2] == 0 &&
      irReadings[3] == 0) {
    error = -3;
  }

  else if (irReadings[0] == 0 &&
           irReadings[1] == 1 &&
           irReadings[2] == 0 &&
           irReadings[3] == 0) {
    error = -1;
  }

  else if (irReadings[0] == 0 &&
           irReadings[1] == 0 &&
           irReadings[2] == 1 &&
           irReadings[3] == 0) {
    error = 1;
  }

  else if (irReadings[0] == 0 &&
           irReadings[1] == 0 &&
           irReadings[2] == 0 &&
           irReadings[3] == 1) {
    error = 3;
  }

  else if (irReadings[0] == 1 &&
           irReadings[1] == 1) {
    error = -2;
  }

  else if (irReadings[2] == 1 &&
           irReadings[3] == 1) {
    error = 2;
  }

  else if (irReadings[1] == 1 &&
           irReadings[2] == 1) {
    error = 0;
  }

  else if (irReadings[0] == 1 &&
           irReadings[1] == 1 &&
           irReadings[2] == 1 &&
           irReadings[3] == 1) {
    error = 0;
  }

  // If no line is detected, keep previous error.
}

////////////////////////////////////////////////////

void pidCalculations() {

  P = kp * error;

  integral += error;
  I = ki * integral;

  derivative = error - previousError;
  D = kd * derivative;

  output = P + I + D;

  previousError = error;
}

////////////////////////////////////////////////////

void changeMotorSpeed() {

  // No line detected
  if (irReadings[0] == 0 &&
      irReadings[1] == 0 &&
      irReadings[2] == 0 &&
      irReadings[3] == 0) {

    analogWrite(RightpwmPin, 0);
    analogWrite(LeftpwmPin, 0);

    digitalWrite(LeftForward, LOW);
    digitalWrite(LeftBackward, HIGH);

    digitalWrite(RightForward, HIGH);
    digitalWrite(RightBackward, LOW);
  }

  // All sensors detect the line
  else if (irReadings[0] == 1 &&
           irReadings[1] == 1 &&
           irReadings[2] == 1 &&
           irReadings[3] == 1) {

    analogWrite(RightpwmPin, 0);
    analogWrite(LeftpwmPin, 0);

    digitalWrite(LeftForward, LOW);
    digitalWrite(LeftBackward, LOW);

    digitalWrite(RightForward, LOW);
    digitalWrite(RightBackward, LOW);
  }

  else {

    LeftnewSpeed = LeftSpeed + output;
    RightnewSpeed = RightSpeed - output;

    LeftnewSpeed = constrain(LeftnewSpeed, 0, 255);
    RightnewSpeed = constrain(RightnewSpeed, 0, 255);

    analogWrite(RightpwmPin, RightnewSpeed);
    analogWrite(LeftpwmPin, LeftnewSpeed);

    digitalWrite(LeftForward, HIGH);
    digitalWrite(LeftBackward, LOW);

    digitalWrite(RightForward, HIGH);
    digitalWrite(RightBackward, LOW);
  }
}

////////////////////////////////////////////////////

void readIRSensors() {

  irReadings[0] = digitalRead(13);
  irReadings[1] = digitalRead(11);
  irReadings[2] = digitalRead(12);
  irReadings[3] = digitalRead(3);
}

////////////////////////////////////////////////////

void serialprinting() {

  Serial.print("Sensors: ");

  for (int i = 0; i < 4; i++) {
    Serial.print(irReadings[i]);
  }

  Serial.print(" | Error: ");
  Serial.print(error);

  Serial.print(" | Left: ");
  Serial.print(LeftnewSpeed);

  Serial.print(" | Right: ");
  Serial.println(RightnewSpeed);
}

////////////////////////////////////////////////////

void setup() {

  pinMode(13, INPUT);
  pinMode(11, INPUT);
  pinMode(12, INPUT);
  pinMode(2, INPUT);

  pinMode(LeftForward, OUTPUT);
  pinMode(LeftBackward, OUTPUT);
  pinMode(LeftpwmPin, OUTPUT);

  pinMode(RightForward, OUTPUT);
  pinMode(RightBackward, OUTPUT);
  pinMode(RightpwmPin, OUTPUT);

  Serial.begin(9600);
}

////////////////////////////////////////////////////

void loop() {

  readIRSensors();
  calculateError();
  pidCalculations();
  changeMotorSpeed();
  serialprinting();
}
