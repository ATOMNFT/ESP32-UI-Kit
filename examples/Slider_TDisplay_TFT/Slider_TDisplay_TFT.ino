// Flex_ESP32_UI_Kit | Created by ATOMNFT
/*
 * ATOMNFT ESP32 UI Kit #006 - TTGO T-Display Slider TFT library example (standalone v1.0.0 source)
 * Original ESP32 TTGO T-Display, ST7789 240x135, landscape.
 * Targets: TFT_eSPI 2.5.43, Arduino ESP32 core 2.0.17.
 * Keep your working TFT_eSPI T-Display setup (Setup25 or equivalent).
 * GPIO0 and GPIO35 are active-low onboard buttons; no touch library.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>

// ---- Board and demo configuration ----
constexpr int SLIDER_DEC_PIN=0, SLIDER_INC_PIN=35, SLIDER_BL_PIN=4;
constexpr int SLIDER_ROTATION=1;
constexpr int SLIDER_MIN=0, SLIDER_MAX=100, SLIDER_STEP=5, SLIDER_INITIAL=50;
constexpr uint32_t BUTTON_DEBOUNCE=25, BUTTON_HOLD=400, BUTTON_REPEAT=100;
constexpr const char *SLIDER_UNIT="%";
TFT_eSPI tft;

// ---- Demo screen and button input ----

ATOMNFT::TFT::Slider slider(tft);
bool sliderReady=false;
ATOMNFT::SliderButtons buttons(BUTTON_DEBOUNCE,BUTTON_HOLD,BUTTON_REPEAT);
static void printLevel(int v) { Serial.printf("Level: %d\n",v); }
static bool decPressed() { return digitalRead(SLIDER_DEC_PIN)==LOW; }
static bool incPressed() { return digitalRead(SLIDER_INC_PIN)==LOW; }

void setup() {
  Serial.begin(115200);
  pinMode(SLIDER_DEC_PIN,INPUT_PULLUP);
  pinMode(SLIDER_INC_PIN,INPUT); // GPIO35 has no internal pull-up; board supplies one.
  pinMode(SLIDER_BL_PIN,OUTPUT); digitalWrite(SLIDER_BL_PIN,HIGH);
  tft.init(); tft.setRotation(SLIDER_ROTATION); tft.fillScreen(slider.style.bg);
  digitalWrite(SLIDER_BL_PIN,HIGH);
  Serial.printf("Display: %d x %d\n",tft.width(),tft.height());
  if (tft.width()!=240 || tft.height()!=135) {
    Serial.println("Check TFT_eSPI T-Display setup and rotation.");
  }
  tft.setTextFont(2); tft.setTextSize(1); tft.setTextDatum(TL_DATUM);
  tft.setTextColor(slider.style.text,slider.style.bg); tft.drawString("ATOMNFT | Slider TFT",8,4);
  tft.setTextDatum(BL_DATUM); tft.drawString("- GPIO 0",8,132);
  tft.setTextDatum(BR_DATUM); tft.drawString("GPIO 35 +",232,132);
  tft.setTextDatum(TL_DATUM);
  sliderReady=slider.begin(8,25,224,86,SLIDER_MIN,SLIDER_MAX,SLIDER_STEP,SLIDER_INITIAL,SLIDER_UNIT);
  if(!sliderReady){Serial.println("Slider init failed");return;}
  slider.onChange(printLevel);
  buttons.begin(decPressed(),incPressed(),millis());
  Serial.printf("Track buffer: %s\n",slider.usesBuffer() ? "9856 bytes" : "direct drawing fallback");
  printLevel(slider.getValue());
}
void loop() {
  if(!sliderReady){delay(10);return;}
  const uint32_t now=millis();
  const int direction=buttons.update(decPressed(),incPressed(),now);
  if (direction) slider.adjust(direction);
  slider.update(now);
  delay(1); // Yield without blocking input or waiting for animation.
}
