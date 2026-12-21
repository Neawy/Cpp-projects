/*
  5-sensor PID line follower - SLOW & ACCURATE version
  Sensor reading: 0 = black line, 1 = white floor.

  Error convention (same as before):
    error > 0 -> line on the S1 (left) side
    error < 0 -> line on the S5 (right) side
*/

// ----- Sensors, left to right -----
const int SENSOR_PINS[5] = {3, 2, 4, 11, 12};   // S1 far left ... S5 far right
const int WEIGHTS[5]     = {4, 2, 0, -2, -4};

// ----- Left motor -----
const int ENA = 5;
const int IN1 = 7;
const int IN2 = 8;
// ----- Right motor -----
const int IN3 = 9;
const int IN4 = 10;
const int ENB = 6;

// ----- PID tuning (strong steering, heavy damping) -----
float Kp = 30.0;
float Ki = 1.5;
float Kd = 1.4;                 // per second
const float I_MAX    = 12.0;
const float D_ALPHA  = 0.80;
const float MAX_CORR = 150.0;

// ----- Speeds (0-255) - slower for accuracy -----
const int BASE_SPEED   = 65;    // straights
const int CORNER_SPEED = 45;    // sharp bends (blended by error)
const int MAX_SPEED    = 130;
const int MIN_PWM      = 40;    // below this the motors stall -> raise if yours need more
const int TURN_SPEED   = 100;   // spin speed when the line is lost
const int GAP_SPEED    = 55;

// ----- Timing -----
const unsigned long LOOP_US = 3000;
const unsigned long GAP_MS  = 150;

// ----- State -----
float error = 0, prevError = 0;
float integral = 0, dFilt = 0;
int   lastDir = 1;              // side the line was last seen (latched hard by outer sensors)
unsigned long lastLoop = 0;
unsigned long lostSince = 0;

#define DEBUG 0

void setup() {
  for (int i = 0; i < 5; i++) pinMode(SENSOR_PINS[i], INPUT);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(ENB, OUTPUT);
  Serial.begin(9600);
  delay(500);
  lastLoop = micros();
}

bool readLine(float &pos) {
  int sum = 0, count = 0;
  bool left = false, right = false;
  for (int i = 0; i < 5; i++) {
    if (digitalRead(SENSOR_PINS[i]) == LOW) {
      sum += WEIGHTS[i];
      count++;
      if (i == 0) left = true;
      if (i == 4) right = true;
    }
  }
  // Outer sensors are the strongest hint of where the line went
  if (left && !right)      lastDir = 1;
  else if (right && !left) lastDir = -1;

  if (count == 0) return false;
  if (count >= 4) { pos = 0; return true; }   // crossing: go straight
  pos = (float)sum / count;
  return true;
}

void setMotor(int en, int inA, int inB, int speed) {
  speed = constrain(speed, -MAX_SPEED, MAX_SPEED);
  if (speed != 0 && abs(speed) < MIN_PWM) speed = (speed > 0) ? MIN_PWM : -MIN_PWM;
  digitalWrite(inA, speed >= 0 ? HIGH : LOW);
  digitalWrite(inB, speed >= 0 ? LOW : HIGH);
  analogWrite(en, abs(speed));
}

void drive(int left, int right) {
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
}

void loop() {
  unsigned long now = micros();
  if (now - lastLoop < LOOP_US) return;
  float dt = (now - lastLoop) / 1000000.0;
  lastLoop = now;

  float pos;
  bool found = readLine(pos);

  // ----- Line lost: never give up, spin toward last known side -----
  if (!found) {
    if (lostSince == 0) lostSince = millis();
    if (millis() - lostSince < GAP_MS && fabs(error) < 2.0) {
      drive(GAP_SPEED, GAP_SPEED);          // tiny gap on a straight
      return;
    }
    if (lastDir > 0) drive(TURN_SPEED, -TURN_SPEED);
    else             drive(-TURN_SPEED, TURN_SPEED);
    integral = 0;
    dFilt = 0;
    return;
  }
  lostSince = 0;

  // ----- PID -----
  error = pos;
  if (fabs(error) > 0.5) lastDir = (error > 0) ? 1 : -1;

  if (error == 0 || (error * prevError) < 0) integral = 0;
  else integral = constrain(integral + error * dt * 100.0, -I_MAX, I_MAX);

  float rawD = (error - prevError) / dt;
  dFilt = D_ALPHA * dFilt + (1.0 - D_ALPHA) * rawD;
  prevError = error;

  float correction = Kp * error + Ki * integral + Kd * dFilt;
  correction = constrain(correction, -MAX_CORR, MAX_CORR);

  // Slow down more the further off the line we are
  float k = min(1.0f, fabs(error) / 3.0f);
  int speed = BASE_SPEED - (int)((BASE_SPEED - CORNER_SPEED) * k);

  // Inside wheel is allowed to go negative -> tight pivot on sharp turns
  drive(speed + correction, speed - correction);

#if DEBUG
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 100) {
    lastPrint = millis();
    Serial.print("err="); Serial.print(error);
    Serial.print(" corr="); Serial.print(correction);
    Serial.print(" spd="); Serial.println(speed);
  }
#endif
}