#include <AZ3166WiFi.h>
#include <OledDisplay.h>

#include <RGB_LED.h>
#include <Sensor.h>
#include <HTS221Sensor.h>
#include <LPS22HBSensor.h>
#include <LSM6DSLSensor.h>
#include <LIS2MDLSensor.h>

// Use the built‑in global Screen object (DO NOT redeclare it)

// I2C bus
DevI2C devI2c(D14, D15);

// Sensors
HTS221Sensor   hts221(devI2c);
LPS22HBSensor  lps22hb(devI2c);
LSM6DSLSensor  lsm6dsl(devI2c, D4, D5);
LIS2MDLSensor  lis2mdl(devI2c);

// Button pins (from AZ3166 core)
#define BUTTON_A USER_BUTTON_A
#define BUTTON_B USER_BUTTON_B

RGB_LED rgbLed;   // IMPORTANT: must create your own instance

// 16×16 ICONS (2 pages × 16 bytes = 32 bytes)

uint8_t ICON_TEMP[32] = {
  0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x18,
  0x18,0x18,0x18,0x18,0x3C,0x3C,0x3C,0x18,
  0x18,0x3C,0x7E,0x7E,0x7E,0x3C,0x18,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

uint8_t ICON_HUMID[32] = {
  0x10,0x38,0x7C,0xFE,0xFE,0xFE,0x7C,0x38,
  0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x10,0x38,0x7C,0xFE,0xFE,0x7C,0x38,0x10,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

uint8_t ICON_PRESSURE[32] = {
  0x3C,0x42,0x81,0x81,0xA5,0x99,0x81,0x81,
  0x99,0xA5,0x81,0x81,0x42,0x3C,0x00,0x00,
  0x3C,0x42,0x81,0x81,0xA5,0x99,0x81,0x81,
  0x99,0xA5,0x81,0x81,0x42,0x3C,0x00,0x00
};

uint8_t ICON_ACCEL[32] = {
  0x10,0x10,0x10,0xFE,0x10,0x10,0x10,0x10,
  0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x10,0x10,0x10,0xFE,0x10,0x10,0x10,0x10,
  0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

uint8_t ICON_GYRO[32] = {
  0x00,0x00,0x38,0x44,0x82,0x82,0x82,0x82,
  0x82,0x82,0x44,0x38,0x00,0x00,0x00,0x00,
  0x00,0x00,0x38,0x44,0x82,0x82,0x82,0x82,
  0x82,0x82,0x44,0x38,0x00,0x00,0x00,0x00
};

uint8_t ICON_MAG[32] = {
  0x3C,0x42,0x81,0xA5,0x99,0x81,0x81,0x99,
  0xA5,0x81,0x42,0x3C,0x00,0x00,0x00,0x00,
  0x3C,0x42,0x81,0xA5,0x99,0x81,0x81,0x99,
  0xA5,0x81,0x42,0x3C,0x00,0x00,0x00,0x00
};

uint8_t ICON_MIC[32] = {
  0x38,0x44,0x82,0x82,0x82,0x82,0x82,0x82,
  0x44,0x38,0x10,0x10,0x7C,0x00,0x00,0x00,
  0x38,0x44,0x82,0x82,0x82,0x82,0x82,0x82,
  0x44,0x38,0x10,0x10,0x7C,0x00,0x00,0x00
};


int page = 0;

void showSplashScreen() {
    Screen.clean();
    Screen.print(1, "MXCHIP IoT DevKit");
    Screen.print(3, "Sensor Dashboard");
    Screen.print(5, "Loading...");

    pinMode(BUTTON_A, INPUT);
    pinMode(BUTTON_B, INPUT);

    unsigned long start = millis();

    while (millis() - start < 2000) {   // 2-second splash
        // Allow skip with Button A
        if (digitalRead(BUTTON_A) == LOW) {
            break;
        }

        // Pulse brightness (triangle wave)
        int t = (millis() - start) % 1000;   // 0–999
        int level = (t < 500) ? t : (1000 - t);  // 0→500→0
        int brightness = map(level, 0, 500, 0, 255);

        // Soft blue pulse
        rgbLed.setColor(0, 0, brightness);

        delay(5);
    }

    rgbLed.turnOff();
    Screen.clean();
}

void setup() {
    Serial.begin(115200);
    delay(500);

    Screen.init();
    showSplashScreen();

    Screen.init();
    Screen.clean();
    Screen.print("MXChip Sensor Icons");

    hts221.init(NULL);
    lps22hb.init(NULL);
    lsm6dsl.init(NULL);
    lis2mdl.init(NULL);

    delay(1000);
}

void loop() {
    float temperature, humidity, pressure;
    int accel[3], gyro[3], mag[3];

    hts221.getTemperature(&temperature);
    hts221.getHumidity(&humidity);
    lps22hb.getPressure(&pressure);
    lsm6dsl.getXAxes(accel);
    lsm6dsl.getGAxes(gyro);
    lis2mdl.getMAxes(mag);

    Screen.clean();

    char buf[32];

    switch (page) {
        case 0:
            Screen.draw(0, 0, 15, 1, ICON_TEMP);
            snprintf(buf, sizeof(buf), "T: %.1f C", temperature);
            Screen.print(2, buf);
            snprintf(buf, sizeof(buf), "H: %.1f %%", humidity);
            Screen.print(3, buf);
            break;

        case 1:
            Screen.draw(0, 0, 15, 1, ICON_PRESSURE);
            snprintf(buf, sizeof(buf), "P: %.1f hPa", pressure);
            Screen.print(2, buf);
            break;

        case 2:
            Screen.draw(0, 0, 15, 1, ICON_ACCEL);
            snprintf(buf, sizeof(buf), "X: %d", accel[0]);
            Screen.print(2, buf);
            snprintf(buf, sizeof(buf), "Y: %d", accel[1]);
            Screen.print(3, buf);
            snprintf(buf, sizeof(buf), "Z: %d", accel[2]);
            Screen.print(4, buf);
            break;

        case 3:
            Screen.draw(0, 0, 15, 1, ICON_GYRO);
            snprintf(buf, sizeof(buf), "X: %d", gyro[0]);
            Screen.print(2, buf);
            snprintf(buf, sizeof(buf), "Y: %d", gyro[1]);
            Screen.print(3, buf);
            snprintf(buf, sizeof(buf), "Z: %d", gyro[2]);
            Screen.print(4, buf);
            break;

        case 4:
            Screen.draw(0, 0, 15, 1, ICON_MAG);
            snprintf(buf, sizeof(buf), "X: %d", mag[0]);
            Screen.print(2, buf);
            snprintf(buf, sizeof(buf), "Y: %d", mag[1]);
            Screen.print(3, buf);
            snprintf(buf, sizeof(buf), "Z: %d", mag[2]);
            Screen.print(4, buf);
            break;

        case 5:
            Screen.draw(0, 0, 15, 1, ICON_MIC);
            Screen.print(2, "Mic active");
            break;
    }

    page = (page + 1) % 6;
    delay(1200);
}
