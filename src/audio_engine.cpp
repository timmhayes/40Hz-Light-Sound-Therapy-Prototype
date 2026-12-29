#include "audio_engine.h"
#include "config.h"
#include "driver/i2s.h"

static int16_t toneBuffers[2][CHUNK_FRAMES * 2];
static int16_t zeroBuffer[CHUNK_FRAMES * 2] = {};

bool AudioEngine_Init() {
    for (int chunk = 0; chunk < 2; chunk++) {
        for (int frame = 0; frame < CHUNK_FRAMES; frame++) {
            const int sampleIndex = chunk * CHUNK_FRAMES + frame;
            const float time = static_cast<float>(sampleIndex) / SAMPLE_RATE;
            const int16_t sample = static_cast<int16_t>(
                sinf(2.0f * PI * CARRIER_FREQ * time) * 23000.0f);
            toneBuffers[chunk][frame * 2] = sample;
            toneBuffers[chunk][frame * 2 + 1] = sample;
        }
    }

    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = I2S_DMA_BUFFER_COUNT,
        .dma_buf_len = CHUNK_FRAMES,
        .use_apll = false,
        .tx_desc_auto_clear = true,
        .fixed_mclk = 0,
    };

    esp_err_t result = i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    if (result != ESP_OK) {
        Serial.printf("I2S driver install failed: %s\n", esp_err_to_name(result));
        return false;
    }

    i2s_pin_config_t pin_config = {
        .mck_io_num = I2S_PIN_NO_CHANGE,
        .bck_io_num = (int)PIN_I2S_BCLK,
        .ws_io_num = (int)PIN_I2S_WS,
        .data_out_num = (int)PIN_I2S_DOUT,
        .data_in_num = I2S_PIN_NO_CHANGE,
    };

    result = i2s_set_pin(I2S_NUM_0, &pin_config);
    if (result != ESP_OK) {
        Serial.printf("I2S pin setup failed: %s\n", esp_err_to_name(result));
        i2s_driver_uninstall(I2S_NUM_0);
        return false;
    }

    return true;
}

bool AudioEngine_WriteChunk(bool active, uint32_t chunkIndex) {
    const int16_t *buffer = active && chunkIndex < CHUNKS_ON
        ? toneBuffers[chunkIndex & 1] : zeroBuffer;
    size_t bytes_written = 0;
    const esp_err_t result = i2s_write(I2S_NUM_0, buffer, sizeof(zeroBuffer),
                                       &bytes_written, portMAX_DELAY);
    return result == ESP_OK && bytes_written == sizeof(zeroBuffer);
}
