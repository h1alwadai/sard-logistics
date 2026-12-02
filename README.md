<div dir="rtl">

# سَرْد اللوجستية | SARD Logistics

**منصة الشحن المبرد التشاركي مع رقابة لحظية على الجودة**

![غلاف المشروع](cover.png)

## الموقع والديمو

- **الموقع الإلكتروني:** https://h1alwadai.github.io/sard-logistics/
- **ديمو التطبيق:** https://h1alwadai.github.io/sard-logistics/demo.html
- **النموذج ثلاثي الأبعاد:** https://h1alwadai.github.io/sard-logistics/truck-3d.html

## نبذة

منصة رقمية لنقل الشحنات الحساسة بالتبريد، تبدأ بخدمة النحّالين والمزارعين في ظهران الجنوب ومنطقة عسير. تربط أصحاب الشحنات بشاحنات التبريد التي لديها مساحات شاغرة أو رحلات عودة فارغة، فيدفع كل عميل مقابل المساحة التي يحتاجها فقط. ترافق الشحنة مستشعرات تتابع الحرارة والرطوبة لحظياً، وتنبّه السائق وصاحب الشحنة فور ظهور خطر، ثم تصدر «جواز جودة رقمياً» عند الاستلام.

## المشكلة

- **لا رقابة لحظية:** نفقت 140 خلية نحل في الطريق من ظهران الجنوب إلى حائل لأن التبريد تعطّل ولم يعلم أحد.
- **تكلفة الشحن المبرد للكميات الصغيرة:** مزارع فراولة لم يستطع إيصال إنتاجه إلى الرياض فاضطر لتجميده ثم إتلاف جزء منه.
- **رحلات العودة الفارغة:** خسارة مالية وبيئية على الناقلين.
- **غياب الدليل:** لا وسيلة موثوقة تثبت ظروف الشحنة طوال الرحلة.

## منتجات ظهران الجنوب ونطاقات حرارتها

| المنتج | نطاق الحرارة |
|---|---|
| فراولة | 1° إلى 4° |
| تين | 0° إلى 4° |
| رمان | 5° إلى 8° |
| فلفل | 7° إلى 10° |
| طماطم | 10° إلى 15° |
| خيار | 10° إلى 13° |
| خلايا نحل | 10° إلى 18° |

نطاقات إرشادية عامة، ويحددها صاحب الشحنة لكل منتج. لا تُجمع في الحجرة الواحدة إلا منتجات تتوافق حرارتها.

## محتويات المستودع

| الملف | المحتوى |
|---|---|
| `index.html` | الموقع التعريفي |
| `demo.html` | ديمو التطبيق: حجز مساحة، تتبع مباشر مع محاكاة عطل التبريد، جواز الجودة، لوحة الناقل |
| `truck-3d.html` | نموذج ثلاثي الأبعاد تفاعلي للشاحنة التشاركية |
| `sard_sensor.ino` و `config.example.h` | كود المستشعر على ESP32 مع DHT22، بإنذار محلي وإرسال القراءات |
| `SARD_Report_AR.pdf` و `cover.png` | تقرير المشروع وصورة الغلاف |

## تشغيل المستشعر

1. ثبّت مكتبتي **DHT sensor library** و **Adafruit Unified Sensor** من مدير المكتبات في Arduino IDE.
2. ضع الملفين `sard_sensor.ino` و `config.example.h` في مجلد اسمه `sard_sensor`.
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

- Website: https://h1alwadai.github.io/sard-logistics/
- App demo: https://h1alwadai.github.io/sard-logistics/demo.html

Team: Hussein Mesfer Al-Wadai (trainee), supervised by Eng. Abdullah Mohammed Al-Wadai, Technical College, Dhahran Al-Janoub (TVTC).
