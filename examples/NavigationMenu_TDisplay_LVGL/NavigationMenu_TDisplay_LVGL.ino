// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original ESP32 TTGO T-Display, ST7789 240x135 landscape.
 * TFT_eSPI Setup25 or equivalent plus LVGL v9 RGB565.
 * GPIO0 short = up; GPIO35 short = down, hold >=500 ms = activate.
 * Serial 115200: u/n/s, 0=instant, a=animated.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>

TFT_eSPI tft;
const ATOMNFT::MenuItem items[] = {
  {"D","Dashboard"}, {"W","WiFi Scanner"}, {"B","Bluetooth"},
  {"S","System Status"}, {"T","Telemetry"}, {"F","Storage"}, {"*","Settings"}
};
ATOMNFT::LVGL::NavigationMenu menu(items, 7, 3);
alignas(4) static uint16_t buffer[240*20];
static bool ready = false;

enum class ButtonEvent { None, Short, Long };

// Active-low, nonblocking debounce with mutually exclusive short/long events.
// Short presses fire only on release; a hold fires once while pressed.
class MenuButton {
  uint8_t pin;
  bool raw = HIGH, stable = HIGH, armed = false, longSent = false;
  uint32_t changedAt = 0, pressedAt = 0;
public:
  explicit MenuButton(uint8_t p) : pin(p) {}
  void begin(uint8_t mode) {
    pinMode(pin, mode);
    raw = stable = digitalRead(pin);
    changedAt = millis();
    armed = false; // Ignore a button already held at boot until released.
    longSent = false;
  }
  ButtonEvent poll(uint32_t now) {
    const bool reading = digitalRead(pin);
    if (reading != raw) {
      raw = reading;
      changedAt = now;
    }
    if (raw != stable && uint32_t(now - changedAt) >= 30) {
      stable = raw;
      if (stable == LOW) {
        armed = true;
        longSent = false;
        pressedAt = changedAt;
      } else {
        const bool notify = armed && !longSent;
        armed = false;
        if (notify) {
          return uint32_t(changedAt - pressedAt) >= 500
            ? ButtonEvent::Long : ButtonEvent::Short;
        }
      }
    }
    if (armed && stable == LOW && raw == LOW && !longSent &&
        uint32_t(now - pressedAt) >= 500) {
      longSent = true;
      return ButtonEvent::Long;
    }
    return ButtonEvent::None;
  }
};

MenuButton upButton(0), downButton(35);

void activated(int i) { Serial.printf("Activated: %s\n", items[i].label); }
void moveMenu(int direction) {
  menu.move(direction);
  Serial.printf("Selected: %s\n", items[menu.selected()].label);
}
void pollButtons() {
  const uint32_t now = millis();
  if (upButton.poll(now) == ButtonEvent::Short) moveMenu(-1);
  const ButtonEvent down = downButton.poll(now);
  if (down == ButtonEvent::Short) moveMenu(1);
  else if (down == ButtonEvent::Long) menu.activate();
}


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
  if (!display) { Serial.println("LVGL display allocation failed"); return; }
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(display, buffer, nullptr, sizeof(buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display, flushDisplay);
  auto* screen = lv_screen_active();
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x0b111b), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  auto* title = lv_label_create(screen);
  lv_label_set_text(title, "MAIN MENU");
  lv_obj_set_style_text_color(title, lv_color_hex(0xffffff), 0);
  lv_obj_set_pos(title, 8, 4);
  auto* footer = lv_label_create(screen);
  lv_label_set_text(footer, "0: Up   35: Down / Hold: OK");
  lv_obj_set_style_text_color(footer, lv_color_hex(0xffffff), 0);
  lv_obj_set_pos(footer, 8, 116);
  menu.style.radius = 5;
  menu.onActivate(activated);
  if (!menu.begin(screen, 8, 24, 224, 28)) {
    Serial.println("Invalid menu geometry or allocation failed");
    return;
  }
  upButton.begin(INPUT_PULLUP);
  downButton.begin(INPUT); // GPIO35 uses the original board's external pull-up.
  Serial.println("GPIO0: up; GPIO35: down / hold 500 ms to activate");
  Serial.printf("Selected: %s\n", items[menu.selected()].label);
  Serial.println("u/n/s = up/down/select; 0/a = instant/animated");
  ready = true;
}

void loop() {
  if (!ready) { delay(100); return; }
  while (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'u') moveMenu(-1);
    else if (cmd == 'n') moveMenu(1);
    else if (cmd == 's') menu.activate();
    else if (cmd == '0') { menu.style.animate = false; Serial.println("Animation disabled"); }
    else if (cmd == 'a') { menu.style.animate = true; Serial.println("Animation enabled"); }
  }
  pollButtons();
  menu.update();
  lv_timer_handler();
  delay(1);
}
