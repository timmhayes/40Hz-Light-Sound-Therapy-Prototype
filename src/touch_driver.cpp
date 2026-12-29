#include "touch_driver.h"
#include "config.h"

#include <Wire.h>

static constexpr uint8_t TOUCH_I2C_ADDRESS = 0x63;
static constexpr uint8_t TOUCH_ID_REGISTER = 0x08;
static constexpr uint8_t TOUCH_DATA_REGISTER = 0x01;
static constexpr int TOUCH_SDA_PIN = 42;
static constexpr int TOUCH_SCL_PIN = 41;
static constexpr int TOUCH_RESET_PIN = 47;

static constexpr uint32_t LONG_PRESS_MS = 1500;

static bool touchWasDown = false;
static bool longPressFired = false;
static uint32_t touchDownTime = 0;
static uint32_t lastI2cErrorLog = 0;

static bool readTouchRegister(uint8_t reg, uint8_t *data, size_t length) {
    Wire.beginTransmission(TOUCH_I2C_ADDRESS);
    Wire.write(reg);
    if (Wire.endTransmission() != 0) {
        return false;
    }

    if (Wire.requestFrom(TOUCH_I2C_ADDRESS, length) != length) {
        while (Wire.available()) {
            Wire.read();
        }
        return false;
    }

    for (size_t index = 0; index < length; index++) {
        data[index] = static_cast<uint8_t>(Wire.read());
    }
    return true;
}

void TouchDriver_Init() {
    Wire.begin(TOUCH_SDA_PIN, TOUCH_SCL_PIN);
    Wire.setClock(400000);

    pinMode(TOUCH_RESET_PIN, OUTPUT);
    digitalWrite(TOUCH_RESET_PIN, LOW);
    delay(20);
    digitalWrite(TOUCH_RESET_PIN, HIGH);
    delay(100);

    uint8_t deviceId[3] = {};
    if (readTouchRegister(TOUCH_ID_REGISTER, deviceId, sizeof(deviceId))) {
        Serial.printf("AXS5106L touch ready (ID %02X %02X %02X)\n",
                      deviceId[0], deviceId[1], deviceId[2]);
    } else {
        Serial.println("AXS5106L touch I2C read failed; check touch wiring");
    }
}

TouchEvent TouchDriver_Poll() {
    uint8_t touchData[14] = {};
    if (!readTouchRegister(TOUCH_DATA_REGISTER, touchData, sizeof(touchData))) {
        const uint32_t now = millis();
        if (now - lastI2cErrorLog >= 1000) {
            Serial.println("AXS5106L touch data read failed");
            lastI2cErrorLog = now;
        }
        return TOUCH_NONE;
    }

    const bool isDown = touchData[1] > 0;
    const uint32_t now = millis();

    if (isDown && !touchWasDown) {
        touchWasDown = true;
        longPressFired = false;
        touchDownTime = now;
        return TOUCH_NONE;
    }

    if (isDown && touchWasDown) {
        if (!longPressFired && (now - touchDownTime >= LONG_PRESS_MS)) {
            longPressFired = true;
            Serial.println("Touch long press detected");
            return TOUCH_LONG_PRESS;
        }
        return TOUCH_NONE;
    }

    if (!isDown && touchWasDown) {
        touchWasDown = false;
        if (!longPressFired) {
            Serial.println("Touch tap detected");
            return TOUCH_TAP;
        }
    }

    return TOUCH_NONE;
}
