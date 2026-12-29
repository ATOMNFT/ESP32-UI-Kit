// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT #002 TFT animated menu demonstration. CYD ESP32-2432S028R 320x240 landscape.
 * TFT_eSPI 2.5.x, XPT2046_Touchscreen 1.4. Touch uses separate VSPI bus.
 * Touch footer or serial: u=up, n=down, s=select, d=direct, b=buffered.
 * 0 disables animations; a restores them. Serial Monitor: 115200 baud.
 */
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Flex_ESP32_UI_Kit_TFT.h>
TFT_eSPI tft;
SPIClass touchBus(VSPI);
XPT2046_Touchscreen touch(33);
const ATOMNFT::MenuItem items[]={{"D","Dashboard"},{"W","WiFi Scanner"},{"B","Bluetooth"},{"S","System Status"},{"T","Telemetry"},{"F","Storage"},{"*","Settings"}};
ATOMNFT::TFT::NavigationMenu menu(tft,items,7,4);
void activated(int i){Serial.printf("Selected: %s\n",items[i].label);}
bool getTouch(int &x,int &y){
 if(!touch.touched())return false;
 TS_Point p=touch.getPoint();
 x=constrain(map(p.x,227,3450,0,319),0L,319L);
 y=constrain(map(p.y,289,3469,0,239),0L,239L);
 return true;
}
void startMenu(bool tryBuffer){
 if(!menu.begin(8,34,304,42,tryBuffer)){
  Serial.println("Invalid menu geometry");return;
 }
 Serial.printf("Menu mode: %s, pixel buffer: %u bytes, animation: %u ms\n",
  menu.usesSprite()?"RGB565 row buffer":"direct",static_cast<unsigned>(menu.bufferBytes()),
  static_cast<unsigned>(menu.style.duration));
}
void setup(){
 Serial.begin(115200);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);tft.fillScreen(0x0841);
 touchBus.begin(25,39,32,33);touch.begin(touchBus);touch.setRotation(1);
 tft.setTextDatum(TL_DATUM);tft.setTextColor(TFT_WHITE,0x0841);tft.drawString("MAIN MENU",12,9,2);
 menu.style.duration=300; // Longer transition to demonstrate custom timing.
 menu.onActivate(activated);startMenu(true);
 tft.setTextDatum(MC_DATUM);tft.setTextColor(TFT_WHITE,0x0841);tft.drawString("UP",48,224,2);tft.drawString("SELECT",160,224,2);tft.drawString("DOWN",270,224,2);
 Serial.println("u=up, n=down, s=select, d=direct, b=buffered, 0=instant, a=animated");
}
void loop(){
 static bool prev=false;static int footer=-1;static uint32_t poll=0;
 while(Serial.available()){
  char cmd=Serial.read();
  if(cmd=='u')menu.move(-1);
  else if(cmd=='n')menu.move(1);
  else if(cmd=='s')menu.activate();
  else if(cmd=='d')startMenu(false);
  else if(cmd=='b')startMenu(true);
  else if(cmd=='0'){menu.style.duration=0;Serial.println("Animation disabled for subsequent selections");}
  else if(cmd=='a'){menu.style.duration=300;Serial.println("Animation enabled");}
 }
 const uint32_t now=millis();
 if(uint32_t(now-poll)>=15){
  poll=now;
  int x=-1,y=-1;bool down=getTouch(x,y);
  if(down&&!prev)footer=y>=210?(x<105?-2:x<214?0:2):-1;
  if(down&&y<210)footer=-1;
  menu.input(down,x,y);
  if(!down&&prev){if(footer==-2)menu.move(-1);else if(footer==2)menu.move(1);else if(footer==0)menu.activate();footer=-1;}
  prev=down;
 }
 menu.update();delay(1);
}
