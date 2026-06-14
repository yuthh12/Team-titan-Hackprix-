#include "esp_camera.h"
#include "Arduino.h"
#include <WiFi.h>
#include <HTTPClient.h>

const int TRIGGER_IN_PIN = 13;

const char* ssid = "nig";
const char* password = "123456789";

const char* laptop_server = "http://10.222.143.12:5000/upload";

#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

void initCameraHardware() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  if (psramFound()) {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  esp_err_t err = esp_camera_init(&config);

  if (err != ESP_OK) {
    Serial.printf("❌ Camera structural initialization failed: 0x%x\n", err);
    return;
  }

  Serial.println("✅ OV2640 Camera Lens Hardware configuration active!");
}

void uploadPhotoToLaptop() {
  Serial.println("\n📸 Inter-chip trigger active! Capturing sensor image frame...");

  camera_fb_t *fb = esp_camera_fb_get();

  if (!fb) {
    Serial.println("❌ Error: Failed to buffer raw frame from lens matrix.");
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("❌ Error: Frame capture skipped due to inactive Wi-Fi connection.");
    esp_camera_fb_return(fb);
    return;
  }

  HTTPClient http;
  http.begin(laptop_server);

  String boundary = "----ESP32CAMBoundary998877";
  http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);

  String headerBoundary =
      "--" + boundary +
      "\r\nContent-Disposition: form-data; name=\"imageFile\"; filename=\"live_capture.jpg\"\r\nContent-Type: image/jpeg\r\n\r\n";

  String footerBoundary = "\r\n--" + boundary + "--\r\n";

  size_t totalPayloadLength =
      headerBoundary.length() + fb->len + footerBoundary.length();

  uint8_t *uploadBuffer = (uint8_t *)malloc(totalPayloadLength);

  if (!uploadBuffer) {
    Serial.println("❌ Error: System Heap allocation failed. Out of memory for processing array.");
    esp_camera_fb_return(fb);
    return;
  }

  memcpy(uploadBuffer, headerBoundary.c_str(), headerBoundary.length());
  memcpy(uploadBuffer + headerBoundary.length(), fb->buf, fb->len);
  memcpy(uploadBuffer + headerBoundary.length() + fb->len,
         footerBoundary.c_str(),
         footerBoundary.length());

  Serial.println("📤 Pushing multi-part binary payload out over local network routing...");

  int responseCode = http.POST(uploadBuffer, totalPayloadLength);

  if (responseCode > 0) {
    String serverResponse = http.getString();
    Serial.printf("🎯 Server responded with Status [%d]: %s\n",
                  responseCode,
                  serverResponse.c_str());
  } else {
    Serial.printf("❌ Critical: Direct Network Pipeline failed. Reason: %s\n",
                  http.errorToString(responseCode).c_str());
  }

  free(uploadBuffer);
  http.end();
  esp_camera_fb_return(fb);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIGGER_IN_PIN, INPUT_PULLDOWN);

  initCameraHardware();

  WiFi.begin(ssid, password);

  Serial.print("📶 Handshaking with local Wi-Fi Router Gateway");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n📡 Connection Established! Core logic entering standby loop...");
}

void loop() {
  if (digitalRead(TRIGGER_IN_PIN) == HIGH) {
    uploadPhotoToLaptop();

    while (digitalRead(TRIGGER_IN_PIN) == HIGH) {
      delay(10);
    }

    Serial.println("🛡️ Main process thread reset. System monitoring restored.");
  }

  delay(10);
}