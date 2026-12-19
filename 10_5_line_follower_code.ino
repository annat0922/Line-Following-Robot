/* ************************************************************************************************* */
// * ECE 201: Line Following Robot * //
/* ************************************************************************************************* */

#include <Wire.h>
#include <Adafruit_MotorShield.h>
#include <math.h>

Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *Motor1 = AFMS.getMotor(1); // left motor
Adafruit_DCMotor *Motor2 = AFMS.getMotor(2); // right motor

const int M1Sp = 50;
const int M2Sp = 50;

const int S_pin = 0;
const int P_pin = 1;
const int I_pin = 2;
const int D_pin = 3;

const float speed = 25;
const float proportion = 0.5;
const float integral = 0.0;
const float derivative = 2.0;

const int numMeas = 10;
const int numPotentiometers = 7;

int SpRead = 0;
int kPRead = 0;
int kIRead = 0;
int kDRead = 0;

int LDR_Pin[7] = {8, 9, 10, 11, 12, 13, 14};
int LDR[7];

int led_Pin = 22;

float Mn[7];
float Mx[7];
float LDRf[7] = {0., 0., 0., 0., 0., 0., 0.};

int MxRead;
int MxIndex;
float AveRead;
int CriteriaForMax;
float WeightedAve;

int im0, im1, im2;

int M1SpeedtoMotor, M2SpeedtoMotor;
float Turn;
int M1P = 0, M2P = 0;

float error = 0;
float lasterror = 0;
float sumerror = 0;
float kP, kI, kD;

unsigned long lastPrint = 0;

const float TURN_LIMIT = 220.0;
const float MAX_PIVOT_BOOST = 70.0;

// ************************************************************************************************* //
void setup() {
  Serial.begin(115200);
  AFMS.begin();

  pinMode(led_Pin, OUTPUT);

  Calibrate();

  ReadPotentiometers();

  delay(1000);

  RunMotors();
}

// ************************************************************************************************* //
void loop() {
  ReadPhotoResistors();

  CalcError();

  PID_Turn();

  RunMotors();

  Print();
}

// ************************************************************************************************* //
void fastBlink() {
  digitalWrite(led_Pin, HIGH);
  delay(70);

  digitalWrite(led_Pin, LOW);
  delay(70);
}

// ************************************************************************************************* //
void slowBlink() {
  digitalWrite(led_Pin, HIGH);
  delay(70);

  digitalWrite(led_Pin, LOW);
  delay(500);
}

// ************************************************************************************************* //
void Calibrate() {
  for (int calii = 0; calii < 0; calii++) {
    slowBlink();
  }

  for (int calii = 0; calii < numMeas; calii++) {
    fastBlink();

    for (int ci = 0; ci < numPotentiometers; ci++) {
      LDRf[ci] = LDRf[ci] + (float)analogRead(LDR_Pin[ci]);
      delay(2);
    }
  }

  for (int cm = 0; cm < numPotentiometers; cm++) {
    Mn[cm] = round(LDRf[cm] / (float)numMeas);
    LDRf[cm] = 0.;
  }

  for (int calii = 0; calii < 5; calii++) {
    slowBlink();
  }

  for (int calii = 0; calii < numMeas; calii++) {
    fastBlink();

    for (int ci = 0; ci < numPotentiometers; ci++) {
      LDRf[ci] = LDRf[ci] + (float)analogRead(LDR_Pin[ci]);
      delay(2);
    }
  }

  for (int cm = 0; cm < numPotentiometers; cm++) {
    Mx[cm] = round(LDRf[cm] / (float)numMeas);
    LDRf[cm] = 0.;
  }
}

// ************************************************************************************************* //
void ReadPotentiometers() {
  SpRead = map(analogRead(S_pin), 0, 1023, 0, speed);
  kPRead = map(analogRead(P_pin), 0, 1023, 0, proportion);
  kIRead = map(analogRead(I_pin), 0, 1023, 0, integral);
  kDRead = map(analogRead(D_pin), 0, 1023, 0, derivative);
}

// ************************************************************************************************* //
void RunMotors() {
  float turnMagnitude = constrain(fabs(Turn), 0.0, TURN_LIMIT);
  float turnFraction = turnMagnitude / TURN_LIMIT;

  float pivotBoost = MAX_PIVOT_BOOST * turnFraction;

  float leftBase = M1Sp + SpRead;
  float rightBase = M2Sp + SpRead;

  if (Turn >= 0) {
    M1SpeedtoMotor = constrain((int)round(leftBase + turnMagnitude), 0, 255);
    M2SpeedtoMotor = constrain((int)round(rightBase - turnMagnitude - pivotBoost), -255, 255);
  } else {
    M1SpeedtoMotor = constrain((int)round(leftBase - turnMagnitude - pivotBoost), -255, 255);
    M2SpeedtoMotor = constrain((int)round(rightBase + turnMagnitude), 0, 255);
  }

  Motor1->setSpeed(abs(M1SpeedtoMotor));
  Motor2->setSpeed(abs(M2SpeedtoMotor));

  if (M1SpeedtoMotor >= 0) {
    Motor1->run(FORWARD);
  } else {
    Motor1->run(BACKWARD);
  }

  if (M2SpeedtoMotor >= 0) {
    Motor2->run(FORWARD);
  } else {
    Motor2->run(BACKWARD);
  }
}

// ************************************************************************************************* //
void ReadPhotoResistors() {
  for (int Li = 0; Li < numPotentiometers; Li++) {
    LDR[Li] = map(analogRead(LDR_Pin[Li]), Mn[Li], Mx[Li], 0, 100);
    LDR[Li] = constrain(LDR[Li], 0, 100);
    delay(2);
  }
}

// ************************************************************************************************* //
void CalcError() {
  MxRead = -99;
  AveRead = 0.0;

  float weightedSum = 0.0;
  float totalRead = 0.0;

  for (int i = 0; i < 7; i++) {
    if (LDR[i] > MxRead) {
      MxRead = LDR[i];
      MxIndex = 3 - i;
      im1 = i;
    }

    AveRead += (float)LDR[i] / 7.0;
    weightedSum += (float)LDR[i] * i;
    totalRead += LDR[i];
  }

  if (totalRead > 0) {
    WeightedAve = weightedSum / totalRead;
    error = 3.0 - WeightedAve;
  } else {
    error = lasterror;
  }

  if (isnan(error)) {
    error = lasterror;
  }
}

// ************************************************************************************************* //
void PID_Turn() {
  kP = 60;
  kI = 0;
  kD = 4;

  Turn = error * kP + sumerror * kI + (error - lasterror) * kD;
  Turn = constrain(Turn, -TURN_LIMIT, TURN_LIMIT);

  sumerror += error;

  if (sumerror > 5) {
    sumerror = 5;
  } else if (sumerror < -5) {
    sumerror = -5;
  }

  lasterror = error;

  M1P = round(Turn);
  M2P = -M1P;
}

// ************************************************************************************************* //
void Print() {
  if (millis() - lastPrint < 50) {
    return;
  }

  lastPrint = millis();

  Serial.print(Turn); Serial.print(" ");
  Serial.print(error); Serial.print(" ");
  Serial.print(sumerror); Serial.print(" ");
  Serial.print(lasterror); Serial.print(" ");

  Serial.print("   |   ");

  Serial.print(SpRead); Serial.print(" ");
  Serial.print(kP); Serial.print(" ");
  Serial.print(kI); Serial.print(" ");
  Serial.print(kD); Serial.print(" ");

  Serial.print("   |   ");

  Serial.print(LDR[0]); Serial.print(" ");
  Serial.print(LDR[1]); Serial.print(" ");
  Serial.print(LDR[2]); Serial.print(" ");
  Serial.print(LDR[3]); Serial.print(" ");
  Serial.print(LDR[4]); Serial.print(" ");
  Serial.print(LDR[5]); Serial.print(" ");
  Serial.print(LDR[6]); Serial.print(" ");

  Serial.print("   |   ");

  Serial.print(MxRead); Serial.print(" ");
  Serial.print(MxIndex); Serial.print(" ");
  Serial.print(error); Serial.print(" ");

  Serial.print("   |   ");

  Serial.print(M1SpeedtoMotor); Serial.print(" ");
  Serial.println(M2SpeedtoMotor);
}