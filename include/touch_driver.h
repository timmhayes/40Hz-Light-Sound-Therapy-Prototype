#pragma once

enum TouchEvent {
    TOUCH_NONE,
    TOUCH_TAP,
    TOUCH_LONG_PRESS
};

void TouchDriver_Init();
TouchEvent TouchDriver_Poll();
