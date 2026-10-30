<div dir="rtl">

# سَرْد اللوجستية | SARD Logistics

**منصة الشحن المبرد التشاركي مع رقابة لحظية على الجودة**

![غلاف المشروع](cover.png)

## نبذة

منصة رقمية لنقل الشحنات الحساسة بالتبريد، تبدأ بخدمة النحّالين والمزارعين في ظهران الجنوب ومنطقة عسير. تربط أصحاب الشحنات بشاحنات التبريد التي لديها مساحات شاغرة أو رحلات عودة فارغة، فيدفع كل عميل مقابل المساحة التي يحتاجها فقط. ترافق الشحنة مستشعرات تتابع الحرارة والرطوبة لحظياً، وتنبّه السائق وصاحب الشحنة فور ظهور خطر، ثم تصدر «جواز جودة رقمياً» عند الاستلام.

## المشكلة

- **لا رقابة لحظية:** لا يعلم السائق ولا صاحب الشحنة بعطل التبريد إلا بعد فوات الأوان.
- **تكلفة الشحن المبرد للكميات الصغيرة:** يضطر صغار المنتجين إلى استئجار شاحنة كاملة أو إلى نقل غير مبرد.
- **رحلات العودة الفارغة:** خسارة مالية وبيئية على الناقلين.
- **غياب الدليل:** لا وسيلة موثوقة تثبت ظروف الشحنة طوال الرحلة.

## محتويات المستودع

| المجلد | المحتوى |
|---|---|
| `index.html` | ديمو المنصة: حجز مساحة، تتبع مباشر مع محاكاة عطل التبريد، جواز الجودة، لوحة الناقل |
| `truck-3d.html` | نموذج ثلاثي الأبعاد تفاعلي للشاحنة التشاركية |
| `sard_sensor.ino` و `config.example.h` | كود المستشعر على ESP32 مع DHT22، بإنذار محلي وإرسال القراءات إلى الخادم |
| `SARD_Report_AR.pdf` و `cover.png` | تقرير المشروع (PDF) وصورة الغلاف |

## تشغيل الديمو

افتح `index.html` في المتصفح مباشرة، أو فعّل GitHub Pages من إعدادات المستودع فيصبح الديمو هو الصفحة الرئيسية لرابط المشروع.

## تشغيل المستشعر

1. ثبّت مكتبتي **DHT sensor library** و **Adafruit Unified Sensor** من مدير المكتبات في Arduino IDE.
2. ضع الملفين `sard_sensor.ino` و `config.example.h` في مجلد اسمه `sard_sensor` (شرط من Arduino IDE).
3. انسخ `config.example.h` باسم `config.h` واكتب فيه بيانات الشبكة ونطاق الحرارة.
4. اختر لوحة **ESP32 Dev Module** وارفع الكود.
5. افتح الشاشة التسلسلية على 115200. عند خروج الحرارة عن النطاق يضيء الثنائي ويعمل الطنان.

**التوصيل:** DHT22 على GPIO 4، الثنائي الضوئي على GPIO 2، الطنان على GPIO 15.

## التقنيات

إنترنت الأشياء (ESP32، DHT22)، الذكاء الاصطناعي للتنبؤ بخطر التلف ومطابقة الشحنات، الحوسبة السحابية، تطبيق ويب وجوال.

## الفريق

- **إعداد المتدرب:** حسين مسفر حسين الوادعي
- **إشراف:** المهندس عبدالله محمد حسين الوادعي

الكلية التقنية والمعهد الصناعي الثانوي بظهران الجنوب، المؤسسة العامة للتدريب التقني والمهني.
مشارك في هاكاثون «رواد التقنية» 2026.

</div>

---

## English summary

**SARD Logistics** is a shared cold-chain shipping platform for small producers (beekeepers and farmers) in Dhahran Al-Janoub and the Asir region. It matches shipments with refrigerated trucks that have spare capacity or empty return trips, monitors temperature and humidity in real time with IoT sensors, alerts the driver and the shipment owner the moment readings leave the allowed range, and issues a **Digital Quality Passport** on delivery.

- `index.html`, `truck-3d.html` — interactive web demo and 3D truck model (open in any browser)
- `sard_sensor.ino`, `config.example.h` — ESP32 + DHT22 sensor node with local alarm and JSON upload
- `SARD_Report_AR.pdf` — project report (Arabic)

Team: Hussein Mesfer Al-Wadai (trainee), supervised by Eng. Abdullah Mohammed Al-Wadai — Technical College, Dhahran Al-Janoub (TVTC).
