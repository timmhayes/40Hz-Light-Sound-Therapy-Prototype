#pragma once

#include <Arduino.h>
#include <atomic>

// Sampling & Modulation Math
#define SAMPLE_RATE            48000
#define GAMMA_FREQ             40.0f
#define CARRIER_FREQ           1000.0f
#define SAMPLES_PER_CYCLE      1200
#define SAMPLES_ACTIVE         600
#define SAMPLES_MUTE           600

#define CHUNK_FRAMES           24
#define CHUNKS_PER_CYCLE       50
#define CHUNKS_ON              25
#define I2S_DMA_BUFFER_COUNT   4

// Each step shifts LED phase by 0.5 ms. If audio starts after the LED,
// increase this value; if audio starts before the LED, decrease it.
#define PIPELINE_OFFSET_CHUNKS 4

static_assert(CHUNK_FRAMES * CHUNKS_PER_CYCLE == SAMPLES_PER_CYCLE, "Invalid gamma period");
static_assert(CHUNK_FRAMES * CHUNKS_ON == SAMPLES_ACTIVE, "Invalid gamma duty cycle");
static_assert(CHUNKS_ON * 2 == CHUNKS_PER_CYCLE, "Gamma duty cycle must be 50 percent");
static_assert(GAMMA_FREQ * SAMPLES_PER_CYCLE == SAMPLE_RATE, "Invalid gamma frequency");
static_assert(CARRIER_FREQ * (2 * CHUNK_FRAMES) == SAMPLE_RATE, "Invalid carrier frequency");
static_assert(PIPELINE_OFFSET_CHUNKS >= 0 && PIPELINE_OFFSET_CHUNKS < CHUNKS_PER_CYCLE,
              "Pipeline offset must fit within one gamma cycle");

// GPIO Pin Allocations
#define PIN_I2S_BCLK           1
#define PIN_I2S_WS             2
#define PIN_I2S_DOUT           3
#define PIN_OPTICAL            4

// Default Session Duration
#define DEFAULT_SESSION_SECS   3600

enum SessionCommand {
    CMD_START,
    CMD_PAUSE,
    CMD_RESET,
    CMD_SET_MODE
};

enum SessionMode {
    MODE_STANDARD = 0,
    MODE_TRAINING = 1
};

extern std::atomic<bool> isSessionActive;
extern std::atomic<uint32_t> remainingSeconds;
extern QueueHandle_t sessionCommandQueue;
