// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original TTGO T-Display (ESP32, ST7789, 240x135 landscape).
 * TFT_eSPI Setup25_TTGO_T_Display.h or equivalent; LVGL v9, RGB565.
 * No touch or physical buttons required.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>

TFT_eSPI tft;
ATOMNFT::LVGL::RadialGauge gauge;
alignas(4) static uint16_t buffer[240*20];
static bool displayReady = false;

void flushDisplay(lv_display_t* d, const lv_area_t* a, uint8_t* pixels) {
  const int w = a->x2 - a->x1 + 1;
  const int h = a->y2 - a->y1 + 1;
  tft.startWrite();
  tft.setAddrWindow(a->x1, a->y1, w, h);
  tft.pushColors(reinterpret_cast<uint16_t*>(pixels), w*h, true);
  tft.endWrite();
  lv_display_flush_ready(d);
}

uint32_t tickMs() { return millis(); }

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);
  Serial.printf("Display: %d x %d\n", tft.width(), tft.height());
  if (tft.width() != 240 || tft.height() != 135) {
    Serial.println("Expected 240x135 landscape. Check TFT_eSPI setup.");
    return;
  }
  tft.fillScreen(TFT_BLACK);
  lv_init();
  lv_tick_set_cb(tickMs);
  lv_display_t* display = lv_display_create(240, 135);
  if (!display) {
    Serial.println("LVGL display allocation failed");
    return;
  }
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(display, buffer, nullptr, sizeof(buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display, flushDisplay);
  lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0x0b111b), 0);
  gauge.begin(lv_screen_active(), 120, "%");
  gauge.setRange(0, 100);
  gauge.model.setThresholds(65, 85);
  displayReady = true;
  Serial.println("LVGL gauge ready");
}

void loop() {
  if (!displayReady) { delay(100); return; }
  static uint32_t prior = 0;
  static int value = 0;
  if (uint32_t(millis() - prior) >= 1000) {
    prior = millis();
    value = (value + 17) % 101;
    gauge.setValue(value);
  }
  gauge.update();
  lv_timer_handler();
  delay(1);
}
