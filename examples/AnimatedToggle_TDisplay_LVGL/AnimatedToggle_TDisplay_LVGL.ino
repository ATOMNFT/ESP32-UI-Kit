// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original ESP32 TTGO T-Display, ST7789 240x135 landscape.
 * TFT_eSPI Setup25 or equivalent plus LVGL v9 RGB565.
 * GPIO0 and GPIO35 active-low onboard buttons; demo state only.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>

TFT_eSPI tft;
ATOMNFT::LVGL::AnimatedToggle wifi, alerts;
alignas(4) static uint16_t buffer[240*20];
static bool ready = false;

// Active-low button; emit one event per debounced press, never while held.
class DebouncedButton {
  uint8_t pin;
  bool raw = HIGH, stable = HIGH;
  uint32_t changedAt = 0;
public:
  explicit DebouncedButton(uint8_t p) : pin(p) {}
  void begin(uint8_t mode) {
    pinMode(pin, mode);
    raw = stable = digitalRead(pin);
    changedAt = millis();
  }
  bool pressed(uint32_t now) {
    const bool reading = digitalRead(pin);
    if (reading != raw) {
      raw = reading;
      changedAt = now;
    }
    if (raw != stable && uint32_t(now - changedAt) >= 30) {
      stable = raw;
      return stable == LOW;
    }
    return false;
  }
};

DebouncedButton wifiButton(0), alertsButton(35);

void onWifi(bool value) { Serial.printf("WiFi demo: %s\n", value ? "ON" : "OFF"); }
void onAlerts(bool value) { Serial.printf("Alerts demo: %s\n", value ? "ON" : "OFF"); }


void flushDisplay(lv_display_t* d, const lv_area_t* a, uint8_t* pixels) {
  int w = a->x2 - a->x1 + 1;
  int h = a->y2 - a->y1 + 1;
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
  auto* screen = lv_screen_active();
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x0b111b), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  auto* title = lv_label_create(screen);
  lv_label_set_text(title, "ANIMATED TOGGLES");
  lv_obj_set_style_text_color(title, lv_color_hex(0xffffff), 0);
  lv_obj_set_pos(title, 12, 11);
  wifi.onChange(onWifi);
  alerts.onChange(onAlerts);
  if (!wifi.begin(screen, 12, 39, 216, 30, "WiFi (GPIO0)", false) ||
      !alerts.begin(screen, 12, 87, 216, 30, "Alerts (GPIO35)", true)) {
    Serial.println("Invalid toggle geometry");
    return;
  }
  // GPIO35 is input-only and has no internal pull-up. The board provides it.
  wifiButton.begin(INPUT_PULLUP);
  alertsButton.begin(INPUT);
  Serial.println("GPIO0: WiFi demo, GPIO35: Alerts demo");
  onWifi(wifi.value());
  onAlerts(alerts.value());
  ready = true;
}

void loop() {
  if (!ready) { delay(100); return; }
  uint32_t now = millis();
  if (wifiButton.pressed(now)) wifi.setValue(!wifi.value());
  if (alertsButton.pressed(now)) alerts.setValue(!alerts.value());
  lv_timer_handler();
  delay(1);
}
