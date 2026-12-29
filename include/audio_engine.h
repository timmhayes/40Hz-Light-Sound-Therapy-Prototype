#pragma once

#include <stdint.h>

bool AudioEngine_Init();
bool AudioEngine_WriteChunk(bool active, uint32_t chunkIndex);
