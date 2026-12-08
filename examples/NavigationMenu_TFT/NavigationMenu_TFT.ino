/* ATOMNFT #002 TFT menu. CYD ESP32-2432S028R 320x240 landscape.
 * TFT_eSPI 2.5.x, XPT2046_Touchscreen 1.4. Touch uses separate VSPI bus.
 * External UP/DOWN/SELECT buttons can call the three menu*() functions.
 */
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <ATOMNFT_TFT.h>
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
void setup(){
 Serial.begin(115200);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);tft.fillScreen(0x0841);
 touchBus.begin(25,39,32,33);touch.begin(touchBus);touch.setRotation(1);
 tft.setTextDatum(TL_DATUM);tft.setTextColor(TFT_WHITE,0x0841);tft.drawString("MAIN MENU",12,9,2);
 menu.onActivate(activated);menu.begin(8,34,304,42);
 tft.setTextDatum(MC_DATUM);tft.drawString("UP",48,224,2);tft.drawString("SELECT",160,224,2);tft.drawString("DOWN",270,224,2);
}
void loop(){
 static bool prev=false;static int footer=-1;static uint32_t poll=0;
 if(uint32_t(millis()-poll)<15)return;poll=millis();
 int x=-1,y=-1;bool down=getTouch(x,y);
 if(down&&!prev)footer=y>=210?(x<105?-2:x<214?0:2):-1;
 if(down&&y<210)footer=-1;
 menu.input(down,x,y);
 if(!down&&prev){if(footer==-2)menu.move(-1);else if(footer==2)menu.move(1);else if(footer==0)menu.activate();footer=-1;}
 prev=down;menu.update();
}
