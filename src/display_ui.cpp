#include "display_ui.h"
#include "config.h"
#include "touch_driver.h"

#include <lvgl.h>
#include <LovyanGFX.hpp>
#include <esp_heap_caps.h>

static constexpr int LCD_NATIVE_WIDTH = 172;
static constexpr int LCD_NATIVE_HEIGHT = 320;
static constexpr int DISPLAY_WIDTH = LCD_NATIVE_HEIGHT;
static constexpr int DISPLAY_HEIGHT = LCD_NATIVE_WIDTH;
static constexpr int LCD_BACKLIGHT_PIN = 46;

class WaveshareDisplay : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 panel;
    lgfx::Bus_SPI bus;

public:
    WaveshareDisplay() {
        auto busConfig = bus.config();
        busConfig.spi_host = SPI2_HOST;
        busConfig.spi_mode = 0;
        busConfig.freq_write = 40000000;
        busConfig.freq_read = 16000000;
        busConfig.pin_sclk = 38;
        busConfig.pin_mosi = 39;
        busConfig.pin_miso = -1;
        busConfig.pin_dc = 45;
        bus.config(busConfig);
        panel.setBus(&bus);

        auto panelConfig = panel.config();
        panelConfig.pin_cs = 21;
        panelConfig.pin_rst = 40;
        panelConfig.pin_busy = -1;
        panelConfig.panel_width = LCD_NATIVE_WIDTH;
        panelConfig.panel_height = LCD_NATIVE_HEIGHT;
        panelConfig.memory_width = 240;
        panelConfig.memory_height = LCD_NATIVE_HEIGHT;
        panelConfig.offset_x = 34;
        panelConfig.offset_y = 0;
        panelConfig.offset_rotation = 4;
        panelConfig.invert = false;
        panel.config(panelConfig);
        setPanel(&panel);
    }
};

static WaveshareDisplay g_lcd;
static lv_disp_draw_buf_t g_drawBuffer;
static lv_color_t *g_drawPixels = nullptr;
static uint32_t g_lastLvglTick = 0;

static UiScreen g_currentScreen = UI_READY;
static uint32_t g_lastCountdown = DEFAULT_SESSION_SECS;
static lv_obj_t *g_screen = nullptr;
static lv_obj_t *g_titleLabel = nullptr;
static lv_obj_t *g_timeLabel = nullptr;
static lv_obj_t *g_statusLabel = nullptr;

static void flushDisplay(lv_disp_drv_t *display, const lv_area_t *area, lv_color_t *pixels) {
    const uint32_t width = static_cast<uint32_t>(area->x2 - area->x1 + 1);
    const uint32_t height = static_cast<uint32_t>(area->y2 - area->y1 + 1);
#if LV_COLOR_16_SWAP != 0
    g_lcd.pushImage(area->x1, area->y1, width, height, reinterpret_cast<uint16_t *>(pixels));
#else
    g_lcd.pushImage(area->x1, area->y1, width, height, reinterpret_cast<uint16_t *>(pixels));
#endif
    lv_disp_flush_ready(display);
}

static void displayUpdateText() {
    if (g_titleLabel == nullptr || g_timeLabel == nullptr || g_statusLabel == nullptr) {
        return;
    }

    uint32_t minutes = g_lastCountdown / 60;
    uint32_t seconds = g_lastCountdown % 60;

    switch (g_currentScreen) {
        case UI_READY:
            lv_label_set_text(g_titleLabel, "READY");
            lv_obj_set_style_text_color(g_titleLabel, lv_color_hex(0x7FF5D4), 0);
            lv_label_set_text(g_statusLabel, "TAP TO START");
            break;
        case UI_RUNNING:
            lv_label_set_text(g_titleLabel, "RUNNING");
            lv_obj_set_style_text_color(g_titleLabel, lv_color_hex(0x7FF5D4), 0);
            lv_label_set_text(g_statusLabel, "40 Hz  •  TAP TO PAUSE");
            break;
        case UI_PAUSED:
            lv_label_set_text(g_titleLabel, "PAUSED");
            lv_obj_set_style_text_color(g_titleLabel, lv_color_hex(0xFFD166), 0);
            lv_label_set_text(g_statusLabel, "TAP: RESUME | HOLD: RESET");
            break;
        case UI_COMPLETE:
            lv_label_set_text(g_titleLabel, "COMPLETE");
            lv_obj_set_style_text_color(g_titleLabel, lv_color_hex(0x7FF5D4), 0);
            lv_label_set_text(g_statusLabel, "TAP TO RESET");
            break;
    }

    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%02lu:%02lu", (unsigned long)minutes, (unsigned long)seconds);
    lv_label_set_text(g_timeLabel, buffer);
}

void DisplayUI_SetScreen(UiScreen newScreen) {
    g_currentScreen = newScreen;
    displayUpdateText();
}

void DisplayUI_Init() {
    lv_init();

    g_lcd.init();
    g_lcd.setRotation(1);
    g_lcd.setColorDepth(16);
    g_lcd.fillScreen(TFT_BLACK);
    pinMode(LCD_BACKLIGHT_PIN, OUTPUT);
    digitalWrite(LCD_BACKLIGHT_PIN, HIGH);

    constexpr uint32_t drawPixelCount = DISPLAY_WIDTH * 32;
    g_drawPixels = static_cast<lv_color_t *>(heap_caps_malloc(
        drawPixelCount * sizeof(lv_color_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
    if (g_drawPixels == nullptr) {
        Serial.println("LVGL draw buffer allocation failed");
        return;
    }
    lv_disp_draw_buf_init(&g_drawBuffer, g_drawPixels, nullptr, drawPixelCount);

    static lv_disp_drv_t displayDriver;
    lv_disp_drv_init(&displayDriver);
    displayDriver.hor_res = DISPLAY_WIDTH;
    displayDriver.ver_res = DISPLAY_HEIGHT;
    displayDriver.flush_cb = flushDisplay;
    displayDriver.draw_buf = &g_drawBuffer;
    if (lv_disp_drv_register(&displayDriver) == nullptr) {
        Serial.println("LVGL display driver registration failed");
        return;
    }

    g_screen = lv_obj_create(NULL);
    lv_obj_set_size(g_screen, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    lv_obj_set_style_bg_color(g_screen, lv_color_hex(0x080D12), 0);

    g_titleLabel = lv_label_create(g_screen);
    lv_obj_align(g_titleLabel, LV_ALIGN_TOP_MID, 0, 14);
    lv_obj_set_style_text_font(g_titleLabel, &lv_font_montserrat_28, 0);

    g_timeLabel = lv_label_create(g_screen);
    lv_obj_align(g_timeLabel, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_font(g_timeLabel, &lv_font_montserrat_48, 0);

    g_statusLabel = lv_label_create(g_screen);
    lv_obj_align(g_statusLabel, LV_ALIGN_BOTTOM_MID, 0, -14);
    lv_obj_set_style_text_font(g_statusLabel, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(g_titleLabel, lv_color_hex(0x7FF5D4), 0);
    lv_obj_set_style_text_color(g_timeLabel, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_color(g_statusLabel, lv_color_hex(0xFFFFFF), 0);

    g_lastCountdown = DEFAULT_SESSION_SECS;
    DisplayUI_SetScreen(UI_READY);
    lv_scr_load(g_screen);
    g_lastLvglTick = millis();
    Serial.println("DisplayUI_Init: LCD and LVGL ready");
}

void DisplayUI_PollTouch() {
    if (sessionCommandQueue == nullptr) {
        return;
    }

    const TouchEvent event = TouchDriver_Poll();
    if (event == TOUCH_NONE) {
        return;
    }

    SessionCommand command = CMD_RESET;
    bool shouldSend = false;

    switch (g_currentScreen) {
        case UI_READY:
            if (event == TOUCH_TAP) {
                command = CMD_START;
                shouldSend = true;
            }
            break;
        case UI_RUNNING:
            if (event == TOUCH_TAP) {
                command = CMD_PAUSE;
                shouldSend = true;
            }
            break;
        case UI_PAUSED:
            if (event == TOUCH_TAP) {
                command = CMD_START;
                shouldSend = true;
            } else if (event == TOUCH_LONG_PRESS) {
                command = CMD_RESET;
                shouldSend = true;
            }
            break;
        case UI_COMPLETE:
            if (event == TOUCH_TAP || event == TOUCH_LONG_PRESS) {
                command = CMD_RESET;
                shouldSend = true;
            }
            break;
    }

    if (shouldSend && xQueueSend(sessionCommandQueue, &command, 0) != pdTRUE) {
        Serial.println("Unable to queue session command");
    }
}

void DisplayUI_Update() {
    uint32_t now = millis();
    lv_tick_inc(now - g_lastLvglTick);
    g_lastLvglTick = now;
    lv_timer_handler();
}

void DisplayUI_SetCountdown(uint32_t secondsRemaining) {
    g_lastCountdown = secondsRemaining;
    if (g_currentScreen != UI_COMPLETE) {
        displayUpdateText();
    }
}

void DisplayUI_TriggerCompletedState() {
    DisplayUI_SetScreen(UI_COMPLETE);
    Serial.println("Session complete");
}

void DisplayUI_EnterReadyState() {
    DisplayUI_SetScreen(UI_READY);
}

void DisplayUI_EnterRunningState() {
    DisplayUI_SetScreen(UI_RUNNING);
}

void DisplayUI_EnterPausedState() {
    DisplayUI_SetScreen(UI_PAUSED);
}
