// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original ESP32 TTGO T-Display, ST7789 240x135 landscape.
 * TFT_eSPI Setup25 or equivalent, LVGL v9 RGB565.
 * GPIO0 queues; GPIO35 dismisses. Serial 115200: q/x.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>

using ATOMNFT::ToastKind;
const char* const names[] = {"INFO", "SUCCESS", "WARNING", "ERROR"};
const char* const messages[] = {"Network scan started", "Settings saved", "Battery level low", "Connection failed"};
static uint8_t nextKind = 0;
static bool ready = false;
TFT_eSPI tft;
alignas(4) static uint16_t buffer[240*20];
static lv_obj_t* statusLabel = nullptr;

ATOMNFT::LVGL::ToastStyle toastStyle() {
  ATOMNFT::LVGL::ToastStyle style;
  style.width = 224;
  style.height = 48;
  style.top = 8;
  return style;
}
ATOMNFT::LVGL::ToastQueue toasts(toastStyle());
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

DebouncedButton queueButton(0), dismissButton(35);


// Advance the cycle only when the FIFO accepts the new toast.
void queueNext() {
  const uint8_t kind = nextKind;
  if (toasts.push(static_cast<ToastKind>(kind), messages[kind], 2500)) {
    nextKind = (nextKind + 1) % 4;
    Serial.printf("Queued %s: %s (pending: %u/6)\n", names[kind], messages[kind],
        static_cast<unsigned>(toasts.pending()));
  } else {
    Serial.printf("Queue full; %s rejected (pending: %u/6)\n", names[kind],
        static_cast<unsigned>(toasts.pending()));
  }
}
void requestDismiss(uint32_t now) {
  toasts.dismiss(now);
  Serial.println("Dismiss requested (visible toast only)");
}
void pollInput(uint32_t now) {
  if (queueButton.pressed(now)) queueNext();
  if (dismissButton.pressed(now)) requestDismiss(now);
  while (Serial.available()) {
    char command = Serial.read();
    if (command == 'q') queueNext();
    else if (command == 'x') requestDismiss(now);
  }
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

lv_obj_t* addLabel(lv_obj_t* parent, const char* text, int y) {
  auto* label = lv_label_create(parent);
  lv_label_set_text(label, text);
  lv_obj_set_style_text_color(label, lv_color_hex(0xffffff), 0);
  lv_obj_set_pos(label, 8, y);
  return label;
}

void updateStatus() {
  static int lastKind = -1, lastPending = -1;
  const int pending = toasts.pending();
  if (lastKind == nextKind && lastPending == pending) return;
  lastKind = nextKind;
  lastPending = pending;
  lv_label_set_text_fmt(statusLabel, "Next: %s   Queue: %d/6", names[nextKind], pending);
}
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
  auto* display = lv_display_create(240, 135);
  if (!display) { Serial.println("LVGL display allocation failed"); return; }
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(display, buffer, nullptr, sizeof(buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display, flushDisplay);
  auto* screen = lv_screen_active();
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x0b111b), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  addLabel(screen, "TOAST NOTIFICATIONS", 63);
  statusLabel = addLabel(screen, "", 84);
  addLabel(screen, "0: Queue    35: Dismiss", 111);
  if (!toasts.begin(screen)) { Serial.println("Invalid toast geometry"); return; }
  queueButton.begin(INPUT_PULLUP);
  dismissButton.begin(INPUT); // GPIO35 uses board pull-up.
  Serial.println("GPIO0: queue next toast; GPIO35: dismiss visible toast");
  Serial.println("Serial q = queue next, x = dismiss; 6 pending plus active");
  updateStatus();
  ready = true;
}

void loop() {
  if (!ready) { delay(100); return; }
  const uint32_t now = millis();
  pollInput(now);
  toasts.update(now);
  updateStatus();
  lv_timer_handler();
  delay(1);
}
