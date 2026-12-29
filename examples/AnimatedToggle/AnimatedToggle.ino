// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT #001 - CYD animated touch toggles; TFT_eSPI 2.5.x, XPT2046_Touchscreen 1.4. */
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Flex_ESP32_UI_Kit_TFT.h>
TFT_eSPI tft;
SPIClass touchBus(VSPI);
XPT2046_Touchscreen touch(33);
ATOMNFT::TFT::AnimatedToggle wifi(tft,16,70,288,34,"WiFi demo",false);
ATOMNFT::TFT::AnimatedToggle alerts(tft,16,125,288,34,"Alerts demo",true);
void onWifi(bool b){Serial.printf("WiFi demo: %s\n",b?"ON":"OFF");}
void onAlerts(bool b){Serial.printf("Alerts demo: %s\n",b?"ON":"OFF");}
void setup(){
 Serial.begin(115200);
 pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);tft.fillScreen(0x0841);
 touchBus.begin(25,39,32,33);touch.begin(touchBus);touch.setRotation(1);
 wifi.onChange(onWifi);alerts.onChange(onAlerts);wifi.begin();alerts.begin();
}
void loop(){
 uint32_t now=millis();
 static uint32_t prev=0; if(uint32_t(now-prev)<12)return;prev=now;
 bool pressed=touch.touched();int x=-1,y=-1;
 if(pressed){
   TS_Point p=touch.getPoint();
   // Raw calibration from the reference CYD; verify against your own display rotation.
   x=constrain(map(p.x,227,3450,0,319),0L,319L);
   y=constrain(map(p.y,289,3469,0,239),0L,239L);
 }
 wifi.input(pressed,x,y,now);alerts.input(pressed,x,y,now);
 wifi.update(now);alerts.update(now);
}
