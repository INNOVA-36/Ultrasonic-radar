# Arduino Ultrasonic Radar — مشروع رادار بالموجات فوق الصوتية

نظام رادار تعليمي يعتمد على **Arduino Uno** وحساس الموجات فوق الصوتية **HC-SR04** لقياس المسافة إلى الأجسام وعرضها لحظياً على واجهة رادار رسومية في اللابتوب باستخدام **Processing 4**.

![شاشة الرادار الحية أثناء العمل](docs/images/radar_live_output.png)

---

## فكرة المشروع وآلية العمل

1. يرسل **Arduino Uno** نبضة إثارة (`10 µs`) إلى طرف `Trig` في حساس **HC-SR04** ليطلق موجات فوق صوتية بتردد `40 kHz`.
2. يقيس الأردوينو زمن عودة الصدى على طرف `Echo` باستخدام `pulseIn(ECHO_PIN, HIGH, 25000UL)`.
3. تُحسب المسافة بالسنتيمتر من سرعة الصوت:
   $$\text{Distance (cm)} = \frac{\text{Duration (µs)} \times 0.034}{2}$$
   ضمن المدى الفعّال **`2 – 400 cm`** (تُرسل القيمة `0` خارج هذا المدى).
4. يرسل الأردوينو القراءات عبر منفذ USB بسرعة **`9600 baud`** بالصيغة:
   ```text
   angle,distance.
   ```
   مثال: `45,56.` أو `90,0.`
5. يستقبل برنامج **Processing** البيانات، ويمسح شعاع الرادار عبر النطاق **`15° – 165°`** مع رسم الأجسام المكتشفة باللون الأحمر ضمن المدى المحدد (`maxRange = 100 cm`).

---

## المكونات والتوصيلات

![التجهيز الفعلي للمكونات](docs/images/hardware_setup.jpg)

| المكوّن | الوظيفة | التوصيل مع Arduino Uno |
|---|---|---|
| **Arduino Uno R3 (CH340)** | قراءة الحساس وإرسال البيانات للابتوب | متصل باللابتوب عبر `USB-B` |
| **HC-SR04** | حساس المسافة بالموجات فوق الصوتية | `VCC → 5V` · `GND → GND` · `Trig → Pin 11` · `Echo → Pin 12` |
| **Breadboard (400 نقطة)** | توزيع التغذية والأرضي | الخط الأحمر `+5V` · الخط الأزرق `GND` |
| **Servo Motor** *(اختياري)* | تدوير الحساس (`15°–165°`) | `Signal → Pin 10` *(انظر الملاحظة الهندسية أدناه)* |

للتفاصيل الكاملة والرسوم التوضيحية:
* 📘 دليل التوصيل والاختبار: [`docs/WIRING_GUIDE.md`](docs/WIRING_GUIDE.md)
* 🗺️ خريطة التوصيلات التفاعلية (تعمل في المتصفح): [`docs/wiring_diagram.html`](docs/wiring_diagram.html)
* 📊 العرض التقديمي للمشروع: [`docs/radar_presentation.pptx`](docs/radar_presentation.pptx)

---

## هيكل ملفات المستودع

```text
.
├── README.md                              # التوثيق الرئيسي للمشروع
├── .gitignore                             # استثناء الملفات المؤقتة ومخرجات البناء
├── arduino/
│   ├── radar_main/
│   │   └── radar_main.ino                 # كود الأردوينو الرئيسي (~44 سطراً، سهل الشرح)
│   └── hardware_test/
│       └── hardware_test.ino              # كود فحص تفاعلي للمكونات عبر Serial Monitor
├── processing/
│   └── radar_display/
│       └── radar_display.pde              # واجهة الرادار الرسومية على اللابتوب (Processing 4)
└── docs/
    ├── WIRING_GUIDE.md                    # دليل التوصيلات وخطوات الفحص بالعربية
    ├── wiring_diagram.html                # خريطة توصيل تفاعلية سلكاً بسلك
    ├── radar_presentation.pptx            # ملف العرض التقديمي الجامعي
    └── images/
        ├── radar_live_output.png          # لقطة شاشة حقيقية لعمل الرادار على اللابتوب
        ├── hardware_setup.jpg             # صورة حقيقية للبورد والمكونات
        └── concept_illustration.jpg       # صورة توضيحية للفكرة العامة
```

---

## طريقة التشغيل السريعة

### المتطلبات
* **Arduino IDE** (لرفع الكود إلى Arduino Uno)
* **Processing 4** (لتشغيل شاشة الرادار الرسومية)
* تعريف **CH340** إذا كانت البورد نسخة Uno SMD Clone

### الخطوات
1. وصّل دائرة الحساس كما في [`docs/WIRING_GUIDE.md`](docs/WIRING_GUIDE.md)، ثم وصّل الأردوينو باللابتوب عبر كابل USB.
2. افتح [`arduino/radar_main/radar_main.ino`](arduino/radar_main/radar_main.ino) في **Arduino IDE**، واختر:
   * **Board:** `Arduino Uno`
   * **Port:** المنفذ الظاهر (مثل `COM5`)
   ثم اضغط **Upload**.
3. تأكد من **إغلاق Serial Monitor** في Arduino IDE.
4. افتح [`processing/radar_display/radar_display.pde`](processing/radar_display/radar_display.pde) في **Processing 4** واضغط **Run (▶)**.

---

## ملاحظات هندسية وحل المشكلات

* **تشغيل السيرفو على طاقة USB:** السيرفو القياسي الكبير (`MG995` / `MG996R`) يسحب تيار إقلاع مرتفعاً يسبب هبوط جهد منفذ USB اللابتوب من `5.09V` إلى `3.65V`، لذلك تم اعتماد الوضع المستقر بالحساس على طاقة USB اللابتوب مباشرة مع مسح الرادار عبر النطاق `15°–165°`. عند الرغبة في تحريك السيرفو فعلياً يُفضّل تغذيته من مصدر `5V 2A` خارجي (مع توحيد `GND` فقط) أو استخدام سيرفو `SG90` صغير.
* **الرسالة `Port unavailable` في Processing:** تأكد من إغلاق **Serial Monitor** في Arduino IDE قبل تشغيل Processing لأن منفذ الـ `COM` يخدم برنامجاً واحداً فقط في نفس الوقت.
* **تعديل مدى العرض:** القيمة الافتراضية للمدى على الشاشة هي `100 cm`؛ يمكن تغييرها من المتغير `int maxRange = 100;` في [`processing/radar_display/radar_display.pde`](processing/radar_display/radar_display.pde).
