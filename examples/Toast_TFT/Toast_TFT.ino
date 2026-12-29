// Flex_ESP32_UI_Kit | Created by ATOMNFT
// #004 CYD TFT toast demo. Configure ILI9341 in TFT_eSPI User_Setup.
#include <Flex_ESP32_UI_Kit_TFT.h>
#include <XPT2046_Touchscreen.h>
#include <SPI.h>
using ATOMNFT::ToastKind;
TFT_eSPI tft;
SPIClass touchSPI(VSPI);
XPT2046_Touchscreen touch(33);
ATOMNFT::TFT::ToastQueue toasts(tft);
void setup();
void loop();
static bool wasDown=false;
void setup(){
 Serial.begin(115200);tft.init();tft.setRotation(1);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 touchSPI.begin(25,39,32,33);touch.begin(touchSPI);touch.setRotation(1);
 tft.fillScreen(0x10C3);tft.setTextColor(TFT_WHITE,0x10C3);tft.drawString("Toast notification demo",12,75,2);
 const char* labels[]={"Info","Success","Warning","Error"};
 for(int i=0;i<4;i++){int x=12+(i%2)*150,y=110+(i/2)*52;tft.fillRoundRect(x,y,140,42,6,0x2107);tft.drawString(labels[i],x+10,y+12,2);}
 if(!toasts.begin()){Serial.println("Invalid toast geometry");return;}
 toasts.push(ToastKind::Info,"Tap a button to queue a toast");
}
void loop(){
 uint32_t now=millis();bool down=touch.touched();
 if(down&&!wasDown){TS_Point p=touch.getPoint();int x=constrain(map(p.x,227,3450,0,319),0,319),y=constrain(map(p.y,289,3469,0,239),0,239);
 if(toasts.hit(x,y))toasts.dismiss(now);
 else {const char* msgs[]={"Network scan started","Settings saved","Battery level low","Connection failed"};
 for(int i=0;i<4;i++){int bx=12+(i%2)*150,by=110+(i/2)*52;if(x>=bx&&x<bx+140&&y>=by&&y<by+42)if(!toasts.push(static_cast<ToastKind>(i),msgs[i]))Serial.println("Toast queue full");}}}
 wasDown=down;toasts.update(now);
}
