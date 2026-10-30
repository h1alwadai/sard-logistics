// Copy this file to config.h and fill in your values.
// انسخ هذا الملف باسم config.h واكتب بياناتك فيه. لا ترفع config.h إلى GitHub.

#pragma once

#define WIFI_SSID      "your-wifi-name"
#define WIFI_PASSWORD  "your-wifi-password"

// Endpoint that receives readings as JSON (HTTP POST).
// For a quick test you can use a free request-inspector URL, or your own server.
#define SERVER_URL     "http://192.168.1.100:3000/api/readings"

#define DEVICE_ID      "SARD-NODE-01"
#define SHIPMENT_ID    "SARD-2026-0142"

// Allowed temperature range in Celsius, set by the shipment owner.
// نطاق الحرارة المسموح يحدده صاحب الشحنة.
#define TEMP_MIN       2.0
#define TEMP_MAX       8.0
