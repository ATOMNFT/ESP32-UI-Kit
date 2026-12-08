/* ATOMNFT #003 TFT radial gauge, CYD ILI9341 landscape 320x240; TFT_eSPI 2.5.x. */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <ATOMNFT_TFT.h>
TFT_eSPI tft;
ATOMNFT::TFT::RadialGauge gauge(tft);
void setup(){
 Serial.begin(115200);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);tft.fillScreen(TFT_BLACK);
 if(!gauge.begin(160,120,85,"%"))Serial.println("Gauge sprite allocation failed");
 gauge.setRange(0,100);gauge.model.setThresholds(65,85);
}
void loop(){
 static uint32_t prior=0;static int value=0;
 if(uint32_t(millis()-prior)>=1000){prior=millis();value=(value+17)%101;gauge.setValue(value);}
 gauge.update();delay(1);
}
