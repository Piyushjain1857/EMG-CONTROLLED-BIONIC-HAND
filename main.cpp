#include <Arduino.h>
#include <Servo.h>

// =====================================
// EMG CONTROLLED BIONIC ARM
// Arduino UNO + MyoWare + 3 MG90S
// =====================================

#define EMG_PIN A3
#define NUM_SERVOS 3

Servo fingers[NUM_SERVOS];

// Servo 1, Servo 2, Servo 3
const byte servoPins[NUM_SERVOS] = {
  3, 5, 6
};

// Open position of each servo
int openAngles[NUM_SERVOS] = {
  20, 20, 20
};

// Closed position of each servo
int closeAngles[NUM_SERVOS] = {
  100, 100, 100
};

// Current servo positions
int currentAngles[NUM_SERVOS];

// EMG settings
float filteredEMG = 0;
float baselineEMG = 0;

const float FILTER_ALPHA = 0.12;

// Hysteresis prevents rapid switching
const int FLEX_MARGIN = 90;
const int RELEASE_MARGIN = 45;

// Timing
const unsigned long SERVO_INTERVAL = 20;
const unsigned long PRINT_INTERVAL = 200;
const unsigned long CALIBRATION_TIME = 3000;

unsigned long lastServoUpdate = 0;
unsigned long lastPrint = 0;

// Hand state
bool handClosed = false;
bool emgReady = false;


// =====================================
// FORWARD DECLARATIONS
// =====================================

void calibrateEMG();
float readEMG();
void detectMuscle(float emgValue);
void updateServos();
void printStatus(float emgValue);


// =====================================
// INITIALIZATION
// =====================================

void setup() {

  Serial.begin(9600);

  pinMode(EMG_PIN, INPUT);

  Serial.println("================================");
  Serial.println(" EMG CONTROLLED BIONIC ARM");
  Serial.println("================================");

  // Attach 3 servos
  for (int i = 0; i < NUM_SERVOS; i++) {

    fingers[i].attach(servoPins[i]);

    currentAngles[i] = openAngles[i];

    fingers[i].write(currentAngles[i]);
  }

  delay(1000);

  calibrateEMG();

  Serial.println("System Ready!");
}


// =====================================
// AUTOMATIC EMG CALIBRATION
// =====================================

void calibrateEMG() {

  Serial.println("Calibrating EMG...");
  Serial.println("Keep muscle relaxed!");

  unsigned long startTime = millis();

  unsigned long total = 0;
  unsigned long samples = 0;

  while (millis() - startTime < CALIBRATION_TIME) {

    int value = analogRead(EMG_PIN);

    total += value;
    samples++;

    delay(5);
  }

  if (samples > 0) {
    baselineEMG = (float)total / samples;
  }

  filteredEMG = baselineEMG;

  emgReady = true;

  Serial.print("Baseline EMG: ");
  Serial.println(baselineEMG);

  Serial.print("Flex Threshold: ");
  Serial.println(baselineEMG + FLEX_MARGIN);

  Serial.print("Release Threshold: ");
  Serial.println(baselineEMG + RELEASE_MARGIN);
}


// =====================================
// READ AND FILTER EMG SIGNAL
// =====================================

float readEMG() {

  int rawValue = analogRead(EMG_PIN);

  // Exponential moving average filter
  filteredEMG =
    FILTER_ALPHA * rawValue +
    (1.0 - FILTER_ALPHA) * filteredEMG;

  return filteredEMG;
}


// =====================================
// DETECT MUSCLE FLEX
// =====================================

void detectMuscle(float emgValue) {

  float flexThreshold =
    baselineEMG + FLEX_MARGIN;

  float releaseThreshold =
    baselineEMG + RELEASE_MARGIN;

  // Muscle contraction
  if (!handClosed &&
      emgValue > flexThreshold) {

    handClosed = true;

    Serial.println("Muscle Flexed -> Closing");
  }

  // Muscle relaxation
  else if (handClosed &&
           emgValue < releaseThreshold) {

    handClosed = false;

    Serial.println("Muscle Relaxed -> Opening");
  }
}


// =====================================
// SMOOTH SERVO MOVEMENT
// =====================================

void updateServos() {

  if (millis() - lastServoUpdate <
      SERVO_INTERVAL) {
    return;
  }

  lastServoUpdate = millis();

  for (int i = 0; i < NUM_SERVOS; i++) {

    int targetAngle;

    if (handClosed) {
      targetAngle = closeAngles[i];
    } else {
      targetAngle = openAngles[i];
    }

    // Move gradually towards target
    if (currentAngles[i] < targetAngle) {

      currentAngles[i]++;

    } else if (currentAngles[i] > targetAngle) {

      currentAngles[i]--;
    }

    fingers[i].write(currentAngles[i]);
  }
}


// =====================================
// SERIAL MONITOR
// =====================================

void printStatus(float emgValue) {

  if (millis() - lastPrint <
      PRINT_INTERVAL) {
    return;
  }

  lastPrint = millis();

  Serial.print("EMG: ");
  Serial.print(emgValue);

  Serial.print(" | Baseline: ");
  Serial.print(baselineEMG);

  Serial.print(" | Hand: ");

  if (handClosed) {
    Serial.println("CLOSED");
  } else {
    Serial.println("OPEN");
  }
}


// =====================================
// MAIN LOOP
// =====================================

void loop() {

  if (!emgReady) {
    return;
  }

  // Read filtered muscle signal
  float emgValue = readEMG();

  // Detect contraction
  detectMuscle(emgValue);

  // Move all 3 servos smoothly
  updateServos();

  // Display sensor information
  printStatus(emgValue);
}
