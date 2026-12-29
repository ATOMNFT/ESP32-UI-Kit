// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT #003 TFT radial gauge, CYD ILI9341 landscape 320x240; TFT_eSPI 2.5.x.
 * Serial 115200: 'd' forces direct drawing; 'b' retries automatic buffering.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>
TFT_eSPI tft;
ATOMNFT::TFT::RadialGauge gauge(tft);
void startGauge(bool tryBuffer){
 if(!gauge.begin(160,120,85,"%",tryBuffer)){
  Serial.println("Invalid gauge geometry");
  return;
 }
 Serial.printf("Gauge mode: %s, pixel buffer: %u bytes\n",
  gauge.isBuffered()?"RGB565 bands":"direct",static_cast<unsigned>(gauge.bufferBytes()));
 gauge.update();
}
void setup(){
 Serial.begin(115200);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);tft.fillScreen(TFT_BLACK);
 gauge.setRange(0,100);gauge.model.setThresholds(65,85);
 startGauge(true);
 Serial.println("Send d for direct drawing or b to retry buffering.");
}
void loop(){
 while(Serial.available()){
  char command=Serial.read();
  if(command=='d')startGauge(false);
  if(command=='b')startGauge(true);
 }
 static uint32_t prior=0;static int value=0;
 if(uint32_t(millis()-prior)>=1000){prior=millis();value=(value+17)%101;gauge.setValue(value);}
 gauge.update();delay(1);
}
