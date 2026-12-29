// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Original TTGO T-Display (ESP32, ST7789, 240x135 landscape).
 * Select TFT_eSPI Setup25_TTGO_T_Display.h or equivalent.
 * No touch or physical buttons required. Serial 115200: d=direct, b=buffered.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>

TFT_eSPI tft;
ATOMNFT::TFT::RadialGauge gauge(tft);
static bool displayReady = false;

void startGauge(bool tryBuffer) {
  if (!gauge.begin(tft.width()/2, tft.height()/2, 60, "%", tryBuffer)) {
    Serial.println("Invalid gauge geometry");
    return;
  }
  Serial.printf("Gauge mode: %s, pixel buffer: %u bytes\n",
    gauge.isBuffered() ? "RGB565 bands" : "direct",
    static_cast<unsigned>(gauge.bufferBytes()));
  gauge.update();
}

void setup() {
  Serial.begin(115200);
  // TFT_eSPI initializes the backlight defined in the selected display setup.
  tft.init();
  tft.setRotation(1);
  Serial.printf("Display: %d x %d\n", tft.width(), tft.height());
  if (tft.width() != 240 || tft.height() != 135) {
    Serial.println("Expected 240x135 landscape. Check TFT_eSPI setup.");
    return;
  }
  displayReady = true;
  tft.fillScreen(TFT_BLACK);
  gauge.setRange(0, 100);
  gauge.model.setThresholds(65, 85);
  startGauge(true);
  Serial.println("Send d for direct drawing or b to retry buffering.");
}

void loop() {
  if (!displayReady) { delay(100); return; }
  while (Serial.available()) {
    char command = Serial.read();
    if (command == 'd') startGauge(false);
    if (command == 'b') startGauge(true);
  }
  static uint32_t prior = 0;
  static int value = 0;
  if (uint32_t(millis() - prior) >= 1000) {
    prior = millis();
    value = (value + 17) % 101;
    gauge.setValue(value);
  }
  gauge.update();
  delay(1);
}
