#include <Arduino.h>
#include "config.h"
#include "audio_engine.h"
#include "optical_engine.h"
#include "display_ui.h"
#include "touch_driver.h"

std::atomic<bool> isSessionActive(false);
std::atomic<uint32_t> remainingSeconds(DEFAULT_SESSION_SECS);
QueueHandle_t sessionCommandQueue = nullptr;

static void handleSessionCommand(SessionCommand cmd) {
    switch (cmd) {
        case CMD_START:
            isSessionActive.store(true);
            DisplayUI_EnterRunningState();
            Serial.println("Session start requested");
            break;
        case CMD_PAUSE:
            isSessionActive.store(false);
            DisplayUI_EnterPausedState();
            Serial.println("Session paused");
            break;
        case CMD_RESET:
            isSessionActive.store(false);
            remainingSeconds.store(DEFAULT_SESSION_SECS);
            DisplayUI_EnterReadyState();
            DisplayUI_SetCountdown(remainingSeconds.load());
            Serial.println("Session reset");
            break;
        case CMD_SET_MODE:
            Serial.println("Mode change requested");
            break;
    }
}

void Core1_NeuroEngineTask(void *pvParameters) {
    if (!AudioEngine_Init()) {
        Serial.println("Audio engine unavailable; real-time task stopped");
        vTaskDelete(NULL);
    }

    uint32_t chunkIndex = 0;

    for (;;) {
        const bool active = isSessionActive.load();
        if (!active) {
            OpticalEngine_Enable(false);
            chunkIndex = 0;
        }

        if (!AudioEngine_WriteChunk(active, chunkIndex)) {
            OpticalEngine_Enable(false);
            isSessionActive.store(false);
            Serial.println("I2S write failed; real-time task stopped");
            vTaskDelete(NULL);
            return;
        }

        if (active && isSessionActive.load()) {
            const int ledChunk = (static_cast<int>(chunkIndex) - PIPELINE_OFFSET_CHUNKS
                                  + CHUNKS_PER_CYCLE) % CHUNKS_PER_CYCLE;
            OpticalEngine_Enable(ledChunk < CHUNKS_ON);
            chunkIndex = (chunkIndex + 1) % CHUNKS_PER_CYCLE;
        } else {
            OpticalEngine_Enable(false);
            chunkIndex = 0;
        }
    }
}

void Core0_HMITask(void *pvParameters) {
    DisplayUI_Init();
    TouchDriver_Init();

    TickType_t lastTick = xTaskGetTickCount();
    for (;;) {
        DisplayUI_PollTouch();
        DisplayUI_Update();

        if ((xTaskGetTickCount() - lastTick) >= pdMS_TO_TICKS(1000)) {
            lastTick = xTaskGetTickCount();
            if (isSessionActive.load() && remainingSeconds.load() > 0) {
                remainingSeconds.fetch_sub(1);
                DisplayUI_SetCountdown(remainingSeconds.load());
                if (remainingSeconds.load() == 0) {
                    isSessionActive.store(false);
                    DisplayUI_TriggerCompletedState();
                }
            }
        }

        SessionCommand pendingCmd = CMD_RESET;
        if (sessionCommandQueue != nullptr && xQueueReceive(sessionCommandQueue, &pendingCmd, 0) == pdTRUE) {
            handleSessionCommand(pendingCmd);
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void setup() {
    OpticalEngine_Init();
    Serial.begin(115200);
    delay(100);
    Serial.println("GENUS firmware boot");

    sessionCommandQueue = xQueueCreate(4, sizeof(SessionCommand));

    xTaskCreatePinnedToCore(
        Core1_NeuroEngineTask, "NeuroEngine", 4096, NULL, 5, NULL, 1
    );

    xTaskCreatePinnedToCore(
        Core0_HMITask, "HMI_Engine", 8192, NULL, 1, NULL, 0
    );
}

void loop() {
    static bool once = false;
    if (!once) {
        once = true;
        Serial.println("Session ready. Use queue-based commands from UI logic once attached.");
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
}
