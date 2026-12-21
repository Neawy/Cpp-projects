/*
  5-sensor PID line follower (black line on white floor)
  Sensor reading: 0 = black line, 1 = white floor.

  Error convention is the same as your 4-sensor code:
    error > 0  -> line is on the S1 (left) side
    error < 0  -> line is on the S5 (right) side
  and drive(base + correction, base - correction) is unchanged,
  so if your 4-sensor robot steered correctly, this one will too.
*/

// ----- Sensors, left to right -----
const int SENSOR_PINS[5] = {3, 2, 4, 11, 12};   // S1 far left ... S5 far right
//   NOTE: S3 (center) moved to pin 4, the only new pin used.
// Weighted position: far-left = +4 ... far-right = -4 (same sign as before)
const int WEIGHTS[5] = {4, 2, 0, -2, -4};

// ----- Left motor -----
const int ENA = 5;  // speed (PWM)
const int IN1 = 7;
const int IN2 = 8;
// ----- Right motor -----
const int IN3 = 9;
const int IN4 = 10;
const int ENB = 6;  // speed (PWM)

// ----- PID tuning -----
float Kp = 22.0;     // proportional: how hard to steer per unit of error
float Ki = 3.0;      // integral: removes constant drift on long curves
float Kd = 0.8;      // derivative (per second): damps wobble
const float I_MAX     = 15.0;   // integral clamp (anti-windup)
const float D_ALPHA   = 0.85;   // derivative low-pass (higher = smoother)
const float MAX_CORR  = 170.0;  // limit on steering correction

// ----- Speeds (0-255) -----
const int BASE_SPEED   = 110;   // speed on straights
const int CORNER_SPEED = 70;    // speed on sharp bends (auto-blended by error)
const int MAX_SPEED    = 180;
const int TURN_SPEED   = 150;   // spin speed when the line is lost
const int GAP_SPEED    = 80;    // speed while crossing a small gap

// ----- Timing -----
const unsigned long LOOP_US = 3000;   // fixed 3 ms control loop
const unsigned long GAP_MS  = 120;    // go straight this long on a gap before spinning

// ----- State -----
float error = 0, prevError = 0;
float integral = 0, dFilt = 0;
int   lastDir = 1;                    // side where the line was last seen
unsigned long lastLoop = 0;
unsigned long lostSince = 0;

#define DEBUG 0                       // set to 1 to print values to Serial

void setup() {
  for (int i = 0; i < 5; i++) pinMode(SENSOR_PINS[i], INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  Serial.begin(9600);
  delay(500);                         // time to put the robot on the line
  lastLoop = micros();
}

// Returns false if no sensor sees the line.
// pos = weighted average of the sensors that see black (fine resolution).
bool readLine(float &pos) {
  int sum = 0, count = 0;
  for (int i = 0; i < 5; i++) {
    if (digitalRead(SENSOR_PINS[i]) == LOW) {   // black
      sum += WEIGHTS[i];
      count++;
    }
  }
  if (count == 0) return false;     // line lost
  if (count >= 4) { pos = 0; return true; }  // crossing / wide mark: go straight
  pos = (float)sum / count;
  return true;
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
  unsigned long now = micros();
  if (now - lastLoop < LOOP_US) return;
  float dt = (now - lastLoop) / 1000000.0;
  lastLoop = now;

  float pos;
  bool found = readLine(pos);

  // ----- Line lost -----
  if (!found) {
    if (lostSince == 0) lostSince = millis();
    unsigned long lost = millis() - lostSince;

    // Small gap on a nearly straight line: just keep going
    if (lost < GAP_MS && fabs(error) < 2.0) {
      drive(GAP_SPEED, GAP_SPEED);
      return;
    }
    // Otherwise spin toward the side where the line disappeared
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

  // Integral with anti-windup; reset when centered or when the error flips sign
  if (error == 0 || (error * prevError) < 0) integral = 0;
  else integral = constrain(integral + error * dt * 1000.0 / 10.0, -I_MAX, I_MAX);

  // Filtered derivative (per second)
  float rawD = (error - prevError) / dt;
  dFilt = D_ALPHA * dFilt + (1.0 - D_ALPHA) * rawD;
  prevError = error;

  float correction = Kp * error + Ki * integral + Kd * dFilt;
  correction = constrain(correction, -MAX_CORR, MAX_CORR);

  // Adaptive speed: fast when centered, slower the further off the line
  float k = min(1.0f, fabs(error) / 4.0f);
  int speed = BASE_SPEED - (int)((BASE_SPEED - CORNER_SPEED) * k);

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