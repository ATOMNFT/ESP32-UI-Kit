// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original ESP32 TTGO T-Display, ST7789 240x135 landscape.
 * TFT_eSPI Setup25 or equivalent.
 * GPIO0 short = up; GPIO35 short = down, hold >=500 ms = activate.
 * Serial 115200: u/n/s, d=direct, b=buffered, 0=instant, a=animated.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>

TFT_eSPI tft;
const ATOMNFT::MenuItem items[] = {
  {"D","Dashboard"}, {"W","WiFi Scanner"}, {"B","Bluetooth"},
  {"S","System Status"}, {"T","Telemetry"}, {"F","Storage"}, {"*","Settings"}
};
ATOMNFT::TFT::NavigationMenu menu(tft, items, 7, 3);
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


bool startMenu(bool tryBuffer) {
  if (!menu.begin(8, 24, 224, 28, tryBuffer)) {
    Serial.println("Invalid menu geometry");
    return false;
  }
  Serial.printf("Menu mode: %s, pixel buffer: %u bytes, animation: %u ms\n",
    menu.usesSprite() ? "RGB565 row buffer" : "direct",
    static_cast<unsigned>(menu.bufferBytes()),
    static_cast<unsigned>(menu.style.duration));
  return true;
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
  tft.fillScreen(0x0841);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, 0x0841);
  tft.drawString("MAIN MENU", 8, 4, 2);
  tft.drawString("0: Up   35: Down / Hold: OK", 8, 116, 2);
  menu.style.radius = 5;
  menu.onActivate(activated);
  if (!startMenu(true)) return;
  upButton.begin(INPUT_PULLUP);
  downButton.begin(INPUT); // GPIO35 uses the original board's external pull-up.
  Serial.println("GPIO0: up; GPIO35: down / hold 500 ms to activate");
  Serial.printf("Selected: %s\n", items[menu.selected()].label);
  Serial.println("u/n/s = up/down/select; d/b = direct/buffer; 0/a = instant/animated");
  ready = true;
}

void loop() {
  if (!ready) { delay(100); return; }
  while (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'u') moveMenu(-1);
    else if (cmd == 'n') moveMenu(1);
    else if (cmd == 's') menu.activate();
    else if (cmd == 'd') startMenu(false);
    else if (cmd == 'b') startMenu(true);
    else if (cmd == '0') { menu.style.duration = 0; Serial.println("Animation disabled"); }
    else if (cmd == 'a') { menu.style.duration = 220; Serial.println("Animation enabled"); }
  }
  pollButtons();
  menu.update();
  delay(1);
}
