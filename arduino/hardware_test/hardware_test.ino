#include <Servo.h>

// Pin mapping (Laptop USB powered, without laser):
// Pin 10 -> Servo signal (PWM)
// Pin 11 -> HC-SR04 Trig
// Pin 12 -> HC-SR04 Echo
const int SERVO_PIN = 10;
const int TRIG_PIN  = 11;
const int ECHO_PIN  = 12;

const unsigned long ECHO_TIMEOUT_US = 25000UL;
const int MIN_DIST_CM = 2;
const int MAX_DIST_CM = 400;

Servo testServo;
int currentServoAngle = 90;

void printMenu() {
  Serial.println();
  Serial.println(F("=== RADAR HARDWARE DIAGNOSTICS READY ==="));
  Serial.println(F("Send a key in Serial Monitor (9600 baud):"));
  Serial.println(F("  1 : Board & LED_BUILTIN blink test (3 blinks)"));
  Serial.println(F("  2 : HC-SR04 ultrasonic test (10 readings)"));
  Serial.println(F("  3 : Servo smooth sweep test (90->45->135->15->165->90)"));
  Serial.println(F("  4 : Hold servo at 90 deg center (for aligning HC-SR04)"));
  Serial.println(F("  5 : Combined test sweep (15..165 step 15)"));
  Serial.println(F("  h : Reprint this menu"));
  Serial.println(F("========================================"));
}

void moveServoSmooth(int targetAngle, int stepDelayMs = 25) {
  targetAngle = constrain(targetAngle, 15, 165);
  int step = (targetAngle >= currentServoAngle) ? 1 : -1;
  while (currentServoAngle != targetAngle) {
    currentServoAngle += step;
    testServo.write(currentServoAngle);
    delay(stepDelayMs);
  }
}

void runLedTest() {
  Serial.println(F("[Test 1] Blinking LED_BUILTIN 3 times..."));
  for (int i = 0; i < 3; ++i) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(300);
    digitalWrite(LED_BUILTIN, LOW);
    delay(300);
  }
  Serial.println(F("[Test 1] Done."));
}

void readUltrasonicSample(unsigned long &durationOut, int &distanceOut) {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  durationOut = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (durationOut == 0) {
    distanceOut = 0;
    return;
  }

  int d = (int)((durationOut * 0.034f) / 2.0f);
  if (d < MIN_DIST_CM || d > MAX_DIST_CM) {
    distanceOut = 0;
  } else {
    distanceOut = d;
  }
}

void runUltrasonicTest() {
  Serial.println(F("[Test 2] Reading HC-SR04 (10 samples)..."));
  for (int i = 1; i <= 10; ++i) {
    unsigned long duration = 0;
    int distance = 0;
    readUltrasonicSample(duration, distance);

    Serial.print(F("  Sample "));
    Serial.print(i);
    Serial.print(F(": duration = "));
    Serial.print(duration);
    Serial.print(F(" us, distance = "));
    Serial.print(distance);
    Serial.println(F(" cm"));

    if (duration == 0) {
      Serial.println(F("    [WARN] duration == 0 (check VCC/GND, Trig=Pin11, Echo=Pin12, or target in range)"));
    }
    delay(300);
  }
  Serial.println(F("[Test 2] Done."));
}

void moveServoAndReport(int angle) {
  Serial.print(F("  Moving servo smoothly to "));
  Serial.print(angle);
  Serial.println(F(" deg"));
  moveServoSmooth(angle, 25);
  delay(600);
}

void runServoSweepTest() {
  Serial.println(F("[Test 3] Servo smooth safety sweep (watch for USB brownout reset)..."));
  const int angles[] = {90, 45, 135, 15, 165, 90};
  for (int i = 0; i < 6; ++i) {
    moveServoAndReport(angles[i]);
  }
  Serial.println(F("[Test 3] Done."));
}

void holdServoCenter() {
  Serial.println(F("[Test 4] Moving smoothly and holding servo at 90 deg center."));
  moveServoSmooth(90, 25);
}

void runCombinedSweep() {
  Serial.println(F("[Test 5] Combined smooth sweep 15..165 deg (step 15)..."));
  for (int angle = 15; angle <= 165; angle += 15) {
    moveServoSmooth(angle, 25);
    delay(250);

    unsigned long duration = 0;
    int distance = 0;
    readUltrasonicSample(duration, distance);

    Serial.print(F("  Angle = "));
    Serial.print(angle);
    Serial.print(F(" deg | Distance = "));
    Serial.print(distance);
    Serial.print(F(" cm (duration = "));
    Serial.print(duration);
    Serial.println(F(" us)"));
  }
  moveServoSmooth(90, 25);
  Serial.println(F("[Test 5] Done. Servo returned to 90 deg."));
}

void setup() {
  Serial.begin(9600);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);

  testServo.attach(SERVO_PIN);
  testServo.write(currentServoAngle);

  delay(400);
  printMenu();
}

void loop() {
  if (!Serial.available()) {
    return;
  }

  char cmd = (char)Serial.read();
  if (cmd == '\r' || cmd == '\n' || cmd == ' ') {
    return;
  }

  switch (cmd) {
    case '1':
      runLedTest();
      break;
    case '2':
      runUltrasonicTest();
      break;
    case '3':
      runServoSweepTest();
      break;
    case '4':
      holdServoCenter();
      break;
    case '5':
      runCombinedSweep();
      break;
    case 'h':
    case 'H':
      printMenu();
      break;
    default:
      Serial.print(F("Unknown command: "));
      Serial.println(cmd);
      printMenu();
      break;
  }
}
