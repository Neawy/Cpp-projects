// ==========================================
// 1. PIN DEFINITIONS
// ==========================================
// 4-Channel IR Sensor Array (Left to Right)
const int S1 = 3;   // Far Left (IR_SENSOR_LEFT2)
const int S2 = 2;   // Mid Left (IR_SENSOR_LEFT1)
const int S3 = 11;  // Mid Right (IR_SENSOR_RIGHT1)
const int S4 = 12;  // Far Right (IR_SENSOR_RIGHT2)

// L298N Motor Driver Pins
const int ENA = 5;   // Left Motor PWM Speed (enableLeftMotor)
const int IN1 = 7;   // Left Motor Direction 1 (leftMotorPin1)
const int IN2 = 8;  // Left Motor Direction 2 (leftMotorPin2)

const int ENB = 6;   // Right Motor PWM Speed (enableRightMotor)
const int IN3 = 9;   // Right Motor Direction 1 (rightMotorPin1)
const int IN4 = 10;   // Right Motor Direction 2 (rightMotorPin2)

// ==========================================
// 2. PID & LITHIUM BATTERY TUNING
// ==========================================
float Kp = 18.0;     // Firm enough to stay on track without wild swings
float Ki = 0.0;      // Keep at 0 for smooth tracks
float Kd = 10.0;     // Balanced damping so it doesn't amplify sensor steps

const int BASE_SPEED = 130;  // Steady cruising PWM for smooth tracking (0-255)
const int MAX_SPEED  = 135;  // Max PWM cap for Lithium battery (0-255)

// PID Variables
float error = 0;
float lastError = 0;
float integral = 0;

void setup() {
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // 1-second delay after switching on battery so you can let go of the car
  delay(1000);
}

void loop() {
  // Read sensors: LOW (0) = Black Surface | HIGH (1) = Light/White Surface
  int s1 = digitalRead(S1); // Far Left
  int s2 = digitalRead(S2); // Mid Left
  int s3 = digitalRead(S3); // Mid Right
  int s4 = digitalRead(S4); // Far Right

  int activeSensors = s1 + s2 + s3 + s4;

  if (activeSensors > 0 && activeSensors < 4) {
    // Weighted position: stronger pull on outer sensors so it doesn't run off the line
    float weightedSum = (s1 * -4.0) + (s2 * -1.5) + (s3 * 1.5) + (s4 * 4.0);
    error = weightedSum / activeSensors;
  } 
  else if (activeSensors == 0) {
    // Line lost: steer firmly back toward last known side to recover the line
    if (lastError > 0) error = 4.0;
    else if (lastError < 0) error = -4.0;
  } 
  else if (activeSensors == 4) {
    // All 4 sensors on light surface
    setMotorSpeeds(0, 0);
    return;
  }

  // PID Calculation
  float P = error;
  integral = constrain(integral + error, -30, 30);
  float I = integral;
  float D = error - lastError;

  float pidOutput = (Kp * P) + (Ki * I) + (Kd * D);
  lastError = error;

  // Apply PID correction to Left & Right PWM
  int leftPWM  = BASE_SPEED + pidOutput;
  int rightPWM = BASE_SPEED - pidOutput;

  setMotorSpeeds(leftPWM, rightPWM);
}

// ==========================================
// 3. MOTOR CONTROL FUNCTION (PWM + DIRECTION)
// ==========================================
void setMotorSpeeds(int leftSpeed, int rightSpeed) {
  leftSpeed  = constrain(leftSpeed, -MAX_SPEED, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, -MAX_SPEED, MAX_SPEED);

  // Left Motor
  if (leftSpeed >= 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, leftSpeed);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, -leftSpeed);
  }

  // Right Motor
  if (rightSpeed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, rightSpeed);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(ENB, -rightSpeed);
  }
}