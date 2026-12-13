import processing.serial.*;

// إعدادات الاتصال التسلسلي مع الأردوينو
Serial myPort;
String portName = "COM5";
String statusMsg = "Connecting...";

int angle = 90;
int distance = 0;
int maxRange = 100; // أقصى مدى معروض على الشاشة (بالسنتيمتر)

void setup() {
  size(1000, 600);
  smooth();
  surface.setTitle("Arduino Ultrasonic Radar");
  textFont(createFont("Arial", 18));
  background(0);

  // الاتصال التلقائي بمنفذ الأردوينو
  try {
    String[] ports = Serial.list();
    String target = portName;
    if (ports.length > 0 && !java.util.Arrays.asList(ports).contains(portName)) {
      target = ports[0];
    }
    myPort = new Serial(this, target, 9600);
    myPort.bufferUntil('.');
    statusMsg = "Connected: " + target;
  } catch (Exception e) {
    statusMsg = "Port unavailable (Close Serial Monitor)";
  }
}

// استقبال البيانات من الأردوينو بصيغة: angle,distance.
void serialEvent(Serial p) {
  try {
    String data = p.readStringUntil('.');
    if (data == null) return;
    data = trim(data.replace(".", ""));
    String[] parts = split(data, ',');
    if (parts.length == 2) {
      angle = constrain(int(trim(parts[0])), 0, 180);
      distance = max(0, int(trim(parts[1])));
    }
  } catch (Exception e) {
    // تجاهل أي حزمة ناقصة أثناء بداية التشغيل
  }
}

void draw() {
  // تلاشي تدريجي لخط المسح الأخضر
  noStroke();
  fill(0, 14);
  rect(0, 0, width, height - 70);

  float maxR = min(width * 0.44, height - 120);

  pushMatrix();
  translate(width / 2.0, height - 85);
  drawGrid(maxR);
  drawSweep(maxR);
  drawObject(maxR);
  popMatrix();

  drawInfo();
}

// رسم شبكة الرادار (الأقواس وخطوط الزوايا والتسميات)
void drawGrid(float maxR) {
  noFill();
  stroke(40, 220, 100, 160);
  strokeWeight(1.5);

  for (int i = 1; i <= 4; i++) {
    float r = maxR * i / 4.0;
    stroke(40, 220, 100, 160);
    noFill();
    arc(0, 0, r * 2, r * 2, PI, TWO_PI);

    fill(90, 240, 140);
    textSize(13);
    textAlign(LEFT, BOTTOM);
    text((maxRange * i / 4) + "cm", r + 4, -3);
  }
  stroke(40, 220, 100, 160);
  line(-maxR, 0, maxR, 0);

  for (int deg = 30; deg <= 150; deg += 30) {
    float rad = radians(deg);
    stroke(40, 220, 100, 160);
    line(0, 0, maxR * cos(rad), -maxR * sin(rad));

    fill(90, 240, 140);
    textSize(14);
    textAlign(CENTER, CENTER);
    text(deg + "°", (maxR + 20) * cos(rad), -(maxR + 20) * sin(rad));
  }
  textSize(18);
}

// رسم خط المسح الأخضر عند الزاوية الحالية
void drawSweep(float maxR) {
  float rad = radians(angle);
  stroke(60, 255, 120);
  strokeWeight(3);
  line(0, 0, maxR * cos(rad), -maxR * sin(rad));
}

// رسم الهدف الأحمر إذا كان ضمن المدى المحدد
void drawObject(float maxR) {
  if (distance <= 0 || distance > maxRange) return;

  float rad = radians(angle);
  float dPx = map(distance, 0, maxRange, 0, maxR);
  stroke(255, 50, 50);
  strokeWeight(5);
  line(dPx * cos(rad), -dPx * sin(rad), maxR * cos(rad), -maxR * sin(rad));
}

// شريط المعلومات السفلي
void drawInfo() {
  fill(10, 18, 14);
  noStroke();
  rect(0, height - 70, width, 70);

  fill(100, 255, 140);
  textAlign(LEFT, CENTER);
  String distText = (distance > 0 && distance <= maxRange) ? (distance + " cm") : "Out of Range";
  text(statusMsg + "   |   Angle: " + angle + "°   |   Distance: " + distText, 24, height - 35);
}
