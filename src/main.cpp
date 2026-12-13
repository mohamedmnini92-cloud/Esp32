#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MPU6050.h>

// إعدادات شاشة OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
MPU6050 mpu;

// عتبة كشف الحركة (يمكن تعديلها حسب الحساسية المطلوبة)
const float MOTION_THRESHOLD = 1.35f;
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 100; // مللي ثانية

void drawStatusScreen(float accelMag, bool moving) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("ESP32 Companion Node");
  display.drawFastHLine(0, 10, SCREEN_WIDTH, SSD1306_WHITE);

  display.setCursor(0, 18);
  display.print("State: ");
  display.println(moving ? "ACTIVE MOTION" : "IDLE / STEADY");

  display.setCursor(0, 34);
  display.print("Accel: ");
  display.print(accelMag, 2);
  display.println(" g");

  display.setCursor(0, 50);
  display.println("I2C: MPU6050 + OLED");

  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(); // SDA = GPIO 21, SCL = GPIO 22 على أغلب لوحات ESP32

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED initialization failed");
    while (true) {
      delay(1000);
    }
  }

  mpu.initialize();
  if (!mpu.testConnection()) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 10);
    display.println("MPU6050 not detected!");
    display.println("Check SDA/SCL wiring.");
    display.display();
    Serial.println("MPU6050 connection failed");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println("System Ready...");
  display.display();
  delay(800);
}

void loop() {
  if (millis() - lastUpdate < UPDATE_INTERVAL) {
    return;
  }
  lastUpdate = millis();

  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // تحويل القيم الخام إلى وحدة الجاذبية (g) عند حساسية ±2g افتراضية
  float gx = ax / 16384.0f;
  float gy = ay / 16384.0f;
  float gz = az / 16384.0f;
  float magnitude = sqrt((gx * gx) + (gy * gy) + (gz * gz));

  bool isMoving = fabs(magnitude - 1.0f) > (MOTION_THRESHOLD - 1.0f);

  Serial.print("Accel Mag (g): ");
  Serial.print(magnitude, 3);
  Serial.print(" | Status: ");
  Serial.println(isMoving ? "MOVING" : "IDLE");

  drawStatusScreen(magnitude, isMoving);
}
