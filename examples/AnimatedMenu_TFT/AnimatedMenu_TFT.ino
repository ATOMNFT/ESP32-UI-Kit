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
struct Item{const char* icon;const char* label;};
const Item items[]={{"D","Dashboard"},{"W","WiFi Scanner"},{"B","Bluetooth"},{"S","System Status"},{"T","Telemetry"},{"F","Storage"},{"*","Settings"}};
constexpr int COUNT=sizeof(items)/sizeof(items[0]),VISIBLE=4,TOP=34,ROW=42;
ATOMNFT::MenuModel nav(COUNT,VISIBLE);
TFT_eSprite canvas(&tft);
bool hasSprite=false,dirty=true;
float smoothRow=0;
void activated(int index){Serial.printf("Selected: %s\n",items[index].label);}
void menuUp(){nav.move(-1);dirty=true;}
void menuDown(){nav.move(1);dirty=true;}
void menuSelect(){nav.activate();}
void drawMenu(){
 if(hasSprite)canvas.fillSprite(0x0841);
 else tft.fillRect(8,TOP,304,ROW*VISIBLE,0x0841);
 for(int i=0;i<VISIBLE;i++){
   int n=nav.first+i;
   if(n>=COUNT)break;
   int py=i*ROW+2;
   uint16_t bg=n==nav.selected?0x04D5:0x2146;
   if(hasSprite){
     canvas.fillRoundRect(0,py,302,ROW-4,7,bg);
     canvas.setTextColor(TFT_WHITE,bg);canvas.setTextDatum(ML_DATUM);
     canvas.drawString(items[n].icon,12,py+ROW/2-2,2);
     canvas.drawString(items[n].label,44,py+ROW/2-2,2);
   }else{
     tft.fillRoundRect(8,TOP+py,302,ROW-4,7,bg);
     tft.setTextColor(TFT_WHITE,bg);tft.setTextDatum(ML_DATUM);
     tft.drawString(items[n].icon,20,TOP+py+ROW/2-2,2);
     tft.drawString(items[n].label,52,TOP+py+ROW/2-2,2);
   }
 }
 if(hasSprite)canvas.pushSprite(8,TOP);
 tft.fillRect(0,210,320,30,0x0841);
 tft.setTextDatum(MC_DATUM);tft.setTextColor(TFT_WHITE,0x0841);
 tft.drawString("UP",48,224,2);tft.drawString("SELECT",160,224,2);tft.drawString("DOWN",270,224,2);
 dirty=false;
}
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
 tft.setTextDatum(TL_DATUM);tft.setTextColor(TFT_WHITE,0x0841);
 tft.drawString("MAIN MENU",12,9,2);
 canvas.setColorDepth(16);hasSprite=canvas.createSprite(304,ROW*VISIBLE)!=nullptr;
 if(!hasSprite)Serial.println("Sprite unavailable; using direct rendering");
 nav.onActivate=activated;drawMenu();
}
void loop(){
 static bool prev=false,wasIn=false;static int pressX,pressY;static uint32_t poll=0;
 uint32_t now=millis();if(uint32_t(now-poll)<15)return;poll=now;
 int x=-1,y=-1;bool down=getTouch(x,y);
 if(down&&!prev){pressX=x;pressY=y;wasIn=true;}
 if(!down&&prev&&wasIn){
   if(pressY>=TOP&&pressY<TOP+ROW*VISIBLE){int n=nav.first+(pressY-TOP)/ROW;if(n<COUNT){nav.select(n);dirty=true;}}
   else if(pressY>=203){if(pressX<105)menuUp();else if(pressX<214)menuSelect();else menuDown();}
   wasIn=false;
 }
 prev=down;
 if(dirty)drawMenu();
}
