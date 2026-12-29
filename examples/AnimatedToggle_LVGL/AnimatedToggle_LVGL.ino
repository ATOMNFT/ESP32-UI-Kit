// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT #002 LVGL v9 menu. CYD 320x240 landscape, TFT_eSPI + XPT2046.
 * LVGL v9 must be configured in lv_conf.h. Use external button/encoder
 * handlers to call menuUp(), menuDown(), menuSelect().
 */
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>
TFT_eSPI tft;
SPIClass touchBus(VSPI);
XPT2046_Touchscreen touch(33);
static uint16_t drawBuffer[320*20];
ATOMNFT::LVGL::AnimatedToggle wifi,alerts;
void onWifi(bool v){Serial.printf("WiFi demo: %s\n",v?"ON":"OFF");}
void onAlerts(bool v){Serial.printf("Alerts demo: %s\n",v?"ON":"OFF");}
void flushDisplay(lv_display_t *d,const lv_area_t *a,uint8_t *p){
 tft.startWrite();tft.setAddrWindow(a->x1,a->y1,a->x2-a->x1+1,a->y2-a->y1+1);
 tft.pushColors(reinterpret_cast<uint16_t*>(p),(a->x2-a->x1+1)*(a->y2-a->y1+1),true);
 tft.endWrite();lv_display_flush_ready(d);
}
bool readTouch(int& x,int& y){
 if(!touch.touched())return false;
 TS_Point p=touch.getPoint();
 x=constrain(map(p.x,227,3450,0,319),0L,319L);
 y=constrain(map(p.y,289,3469,0,239),0L,239L);return true;
}
void readPointer(lv_indev_t*,lv_indev_data_t* data){
 int x,y;if(readTouch(x,y)){data->point.x=x;data->point.y=y;data->state=LV_INDEV_STATE_PRESSED;}
 else data->state=LV_INDEV_STATE_RELEASED;
}
void createMenu(){
 auto* root=lv_screen_active();lv_obj_set_style_bg_color(root,lv_color_hex(0x0b111b),0);lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
 wifi.onChange(onWifi);alerts.onChange(onAlerts);
 wifi.begin(root,16,70,288,34,"WiFi demo",false);
 alerts.begin(root,16,125,288,34,"Alerts demo",true);
}
uint32_t ticks(){return millis();}
void setup(){
 Serial.begin(115200);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);touchBus.begin(25,39,32,33);touch.begin(touchBus);touch.setRotation(1);
 lv_init();lv_tick_set_cb(ticks);
 lv_display_t* d=lv_display_create(320,240);
 lv_display_set_color_format(d,LV_COLOR_FORMAT_RGB565);
 lv_display_set_buffers(d,drawBuffer,nullptr,sizeof(drawBuffer),LV_DISPLAY_RENDER_MODE_PARTIAL);
 lv_display_set_flush_cb(d,flushDisplay);
 lv_indev_t* indev=lv_indev_create();lv_indev_set_type(indev,LV_INDEV_TYPE_POINTER);
 lv_indev_set_display(indev,d);lv_indev_set_read_cb(indev,readPointer);
 createMenu();
}
void loop(){lv_timer_handler();delay(1);}
