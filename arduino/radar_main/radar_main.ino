// تعريف أرجل حساس الموجات فوق الصوتية HC-SR04
const int TRIG_PIN = 11;
const int ECHO_PIN = 12;

// نطاق زوايا المسح على شاشة الرادار والفاصل الزمني بين القراءات
const int MIN_ANGLE  = 15;
const int MAX_ANGLE  = 165;
const int STEP_DELAY = 30;

// دالة قياس المسافة بالسنتيمتر
int getDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return 0;

  int distance = (duration * 0.034) / 2;
  if (distance < 2 || distance > 400) return 0;
  return distance;
}

// إرسال الزاوية والمسافة إلى اللابتوب بصيغة: زاوية,مسافة.
void sendReading(int angle) {
  Serial.print(angle);
  Serial.print(',');
  Serial.print(getDistanceCm());
  Serial.print('.');
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  for (int angle = MIN_ANGLE; angle <= MAX_ANGLE; angle++) {
    sendReading(angle);
    delay(STEP_DELAY);
  }

  for (int angle = MAX_ANGLE; angle >= MIN_ANGLE; angle--) {
    sendReading(angle);
    delay(STEP_DELAY);
  }
}
