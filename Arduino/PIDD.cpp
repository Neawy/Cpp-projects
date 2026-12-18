/*
rule 1: don't sell your code for $$$
*/

// PID line follower, 4 sensors, L298N driver
// Sensor reading: 0 = black line, 1 = white floor. 1001 = centered.

// Sensors, left to right

const int S1 = 3;   // far left
const int S2 = 2;   // middle left
const int S3 = 11;   // middle right
const int S4 = 12;   // far right

// Left motor
const int ENA = 5;  // speed (PWM)
const int IN1 = 7;
const int IN2 = 8;
// Right motor
const int IN3 = 9;
const int IN4 = 10;
const int ENB = 6; // speed (PWM)

// ----- Tuning -----
float Kp = 35;
float Ki = 0;
float Kd = 60;
const int BASE_SPEED = 90;   // straight speed, 0-255
const int MAX_SPEED  = 150;
const int TURN_SPEED = 150;   // spin speed when a sharp turn loses the line

int error = 0;        // + means turn right, - means turn left
int prevError = 0;
float integral = 0;
float derivative = 0;

void setup() {
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  Serial.begin(9600);
  delay(200);        // time to put the robot on the line , 67 67 
}

byte readSensors() {
  return (digitalRead(S1) << 3) |
         (digitalRead(S2) << 2) |
         (digitalRead(S3) << 1) |
          digitalRead(S4);
}

// speed from -255 (backward) to 255 (forward)
void setMotor(int en, int inA, int inB, int speed) {
  speed = constrain(speed, -MAX_SPEED, MAX_SPEED);
  digitalWrite(inA, speed >= 0 ? HIGH : LOW);
  digitalWrite(inB, speed >= 0 ? LOW : HIGH);
  analogWrite(en, abs(speed));
}

void drive(int left, int right) {
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
}

void loop() {
  byte sensors = readSensors();

  switch (sensors) {
    case 0b1001: error = 0;  break;   // straight
    case 0b0000: error = 0;  break;   // crossing: go straight

    case 0b1101: error = -1;  break;   // a little right
    case 0b1000: error = -2;  break;   // right
    case 0b1100: error = -3;  break;   // more right
    case 0b1110: error = -4;  break;   // right hard

    case 0b1011: error = 1; break;   // a little left
    case 0b0001: error = 2; break;   // left
    case 0b0011: error = 3; break;   // more left
    case 0b0111: error = 4; break;   // left hard

    // 1111 (line lost or in a sensor gap) and odd readings: 
    // keep the last error because Вола 
    default: break;
  }

  // Line lost after a hard turn: spin until it is found again
  if (sensors == 0b1111 && abs(error) == 4) {
    if (error > 0) drive(TURN_SPEED, -TURN_SPEED);
    else           drive(-TURN_SPEED, TURN_SPEED);
    prevError = error;
    integral = 0;
    derivative = 0;
    delay(5);
    return;
  }

  // PID
  if (error == 0) integral = 0;
  else integral = constrain(integral + error, -100, 100);

  // smoothed, so the D effect lasts longer than one loop
  derivative = 0.8 * derivative + 0.2 * (error - prevError);
  prevError = error;

  float correction = Kp * error + Ki * integral + Kd * derivative;

  drive(BASE_SPEED + correction, BASE_SPEED - correction);

  delay(5);
}