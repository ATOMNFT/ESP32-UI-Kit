// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original ESP32 TTGO T-Display, ST7789 240x135 landscape.
 * TFT_eSPI Setup25 or equivalent. GPIO0 queues; GPIO35 dismisses.
 * Serial 115200: q=queue next, x=dismiss. No touch input.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>

using ATOMNFT::ToastKind;
const char* const names[] = {"INFO", "SUCCESS", "WARNING", "ERROR"};
const char* const messages[] = {"Network scan started", "Settings saved", "Battery level low", "Connection failed"};
static uint8_t nextKind = 0;
static bool ready = false;
TFT_eSPI tft;

ATOMNFT::TFT::ToastStyle toastStyle() {
  ATOMNFT::TFT::ToastStyle style;
  style.width = 224;
  style.height = 48;
  style.top = 8;
  return style;
}
ATOMNFT::TFT::ToastQueue toasts(tft, toastStyle());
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

void updateStatus() {
  static int lastKind = -1, lastPending = -1;
  const int pending = toasts.pending();
  if (lastKind == nextKind && lastPending == pending) return;
  lastKind = nextKind;
  lastPending = pending;
  char line[48];
  snprintf(line, sizeof(line), "Next: %s   Queue: %d/6", names[nextKind], pending);
  // The toast owns y=8..55 exclusively.
  tft.fillRect(8, 84, 224, 18, 0x10C3);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, 0x10C3);
  tft.drawString(line, 8, 84, 2);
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
  tft.fillScreen(0x10C3);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, 0x10C3);
  tft.drawString("TOAST NOTIFICATIONS", 8, 63, 2);
  tft.drawString("0: Queue    35: Dismiss", 8, 111, 2);
  if (!toasts.begin()) { Serial.println("Invalid toast geometry"); return; }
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
  delay(1);
}
