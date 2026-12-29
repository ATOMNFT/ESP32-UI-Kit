// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT UI Kit #006 - Slider TFT library example (standalone v1.0.1 source)
 * CYD ESP32-2432S028R, landscape; TFT_eSPI 2.5.43,
 * XPT2046_Touchscreen 1.4, Arduino ESP32 core 2.0.17 (targets, not verified).
 * Use your working TFT_eSPI board setup. Touch uses separate VSPI bus.
 */
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>
#include <XPT2046_Touchscreen.h>

// ---- Board configuration ----
constexpr int SLIDER_TOUCH_CS=33, SLIDER_TOUCH_CLK=25, SLIDER_TOUCH_MISO=39, SLIDER_TOUCH_MOSI=32;
constexpr int SLIDER_BACKLIGHT=21;
// Raw endpoints: adjust using serial output; reverse endpoints to invert axes.
constexpr int RAW_X0=200, RAW_X1=3700, RAW_Y0=240, RAW_Y1=3800;
constexpr bool SWAP_AXES=false;
constexpr bool LOG_RAW=false;
TFT_eSPI tft;
SPIClass touchSPI(VSPI);
XPT2046_Touchscreen touch(SLIDER_TOUCH_CS);

// ---- Demo and touch adapter ----
ATOMNFT::TFT::Slider slider(tft);
bool sliderReady=false;
static void printLevel(int v){Serial.printf("Level: %d\n",v);}
uint32_t lastPoll=0;
void setup(){
  Serial.begin(115200);
  pinMode(SLIDER_BACKLIGHT,OUTPUT); digitalWrite(SLIDER_BACKLIGHT,HIGH);
  tft.init(); tft.setRotation(1); tft.fillScreen(slider.style.bg);
  touchSPI.begin(SLIDER_TOUCH_CLK,SLIDER_TOUCH_MISO,SLIDER_TOUCH_MOSI,SLIDER_TOUCH_CS);
  touch.begin(touchSPI); touch.setRotation(1);
  tft.setTextColor(slider.style.text,slider.style.bg); tft.setTextDatum(TL_DATUM);
  tft.drawString("ATOMNFT | Touch Slider",20,20,2);
  tft.drawString("Drag to adjust in 5% steps",20,45,2);
  sliderReady=slider.begin(20,85,280,96,0,100,5,50,"%");
  if(!sliderReady){Serial.println("Slider init failed");return;}
  slider.onChange(printLevel);
  Serial.printf("Track buffer: %u bytes\n",unsigned(slider.bufferBytes()));
  printLevel(slider.getValue());
}
void loop(){
  if(!sliderReady){delay(10);return;}
  uint32_t now=millis();
  if((uint32_t)(now-lastPoll)>=20){
    lastPoll=now;
    bool down=touch.touched(); int px=0,py=0;
    if(down){
      TS_Point p=touch.getPoint();
      if(LOG_RAW) Serial.printf("raw %d %d\n",p.x,p.y);
      int rx=SWAP_AXES?p.y:p.x, ry=SWAP_AXES?p.x:p.y;
      px=constrain(map(rx,RAW_X0,RAW_X1,0,tft.width()-1),0,tft.width()-1);
      py=constrain(map(ry,RAW_Y0,RAW_Y1,0,tft.height()-1),0,tft.height()-1);
    }
    slider.input(down,px,py);
  }
  slider.update(now);
  delay(1);
}
