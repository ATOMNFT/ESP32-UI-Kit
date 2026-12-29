// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original ESP32 TTGO T-Display, ST7789 240x135 landscape.
 * TFT_eSPI Setup25 or equivalent; GPIO0 and GPIO35 active-low onboard buttons.
 * Demo state only; no Wi-Fi or alert service is started.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>

TFT_eSPI tft;
ATOMNFT::TFT::AnimatedToggle wifi(tft, 12, 39, 216, 30, "WiFi (GPIO0)", false);
ATOMNFT::TFT::AnimatedToggle alerts(tft, 12, 87, 216, 30, "Alerts (GPIO35)", true);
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
  tft.drawString("ANIMATED TOGGLES", 12, 11, 2);
  wifi.onChange(onWifi);
  alerts.onChange(onAlerts);
  wifi.begin();
  alerts.begin();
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
  const uint32_t now = millis();
  if (wifiButton.pressed(now)) wifi.setValue(!wifi.value(), now);
  if (alertsButton.pressed(now)) alerts.setValue(!alerts.value(), now);
  wifi.update(now);
  alerts.update(now);
  delay(1);
}
