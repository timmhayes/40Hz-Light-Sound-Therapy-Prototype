#include <Arduino.h>
#include <assert.h>
#include "config.h"

static void ValidateTimingMath() {
    const uint32_t gammaPeriodSamples = SAMPLE_RATE / static_cast<uint32_t>(GAMMA_FREQ);
    assert(gammaPeriodSamples == SAMPLES_PER_CYCLE);
    assert(SAMPLES_PER_CYCLE == 1200);
    assert(SAMPLES_ACTIVE == 600);
    assert(SAMPLES_MUTE == 600);

    const uint32_t carrierPeriodSamples = SAMPLE_RATE / static_cast<uint32_t>(CARRIER_FREQ);
    assert(carrierPeriodSamples == 48);
    assert((SAMPLES_ACTIVE / carrierPeriodSamples) == 12);

    Serial.println("Timing check OK: 48kHz / 40Hz = 1200 samples, 50% duty, 1000Hz carrier = 48 samples/cycle");
}

void setup() {
    Serial.begin(115200);
    delay(200);
    ValidateTimingMath();
    Serial.println("GENUS phase sync validation pass");
}

void loop() {
    delay(1000);
    Serial.println("tick");
}
