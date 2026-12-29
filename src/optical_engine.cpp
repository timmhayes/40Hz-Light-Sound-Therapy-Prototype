#include "optical_engine.h"
#include "config.h"

void OpticalEngine_Init() {
    pinMode(PIN_OPTICAL, OUTPUT);
    digitalWrite(PIN_OPTICAL, LOW);
}

void OpticalEngine_Enable(bool enable) {
    digitalWrite(PIN_OPTICAL, enable ? HIGH : LOW);
}
