#pragma once

#include <Arduino.h>

enum UiScreen {
    UI_READY,
    UI_RUNNING,
    UI_PAUSED,
    UI_COMPLETE
};

void DisplayUI_Init();
void DisplayUI_PollTouch();
void DisplayUI_Update();
void DisplayUI_SetCountdown(uint32_t secondsRemaining);
void DisplayUI_TriggerCompletedState();
void DisplayUI_EnterReadyState();
void DisplayUI_EnterRunningState();
void DisplayUI_EnterPausedState();
void DisplayUI_SetScreen(UiScreen newScreen);
