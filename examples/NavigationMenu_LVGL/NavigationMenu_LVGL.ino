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
const ATOMNFT::MenuItem items[]={{"D","Dashboard"},{"W","WiFi Scanner"},{"B","Bluetooth"},{"S","System Status"},{"T","Telemetry"},{"F","Storage"},{"*","Settings"}};
ATOMNFT::LVGL::NavigationMenu menu(items,7,4);
static uint16_t drawBuffer[320*20];
void activated(int i){Serial.printf("Activated: %s\n",items[i].label);}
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
void footerClick(lv_event_t* e){int d=(int)(intptr_t)lv_event_get_user_data(e);if(d)menu.move(d);else menu.activate();}
void createMenu(){
 auto* root=lv_screen_active();lv_obj_set_style_bg_color(root,lv_color_hex(0x0b111b),0);lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
 auto* title=lv_label_create(root);lv_label_set_text(title,"MAIN MENU");lv_obj_set_pos(title,10,8);lv_obj_set_style_text_color(title,lv_color_white(),0);
 menu.onActivate(activated);menu.begin(root,8,34,306,42);
 const char* controls[]={"UP","SELECT","DOWN"};
 for(int i=0;i<3;i++){auto* b=lv_button_create(root);lv_obj_set_pos(b,8+i*104,207);lv_obj_set_size(b,96,30);lv_obj_add_event_cb(b,footerClick,LV_EVENT_CLICKED,(void*)(intptr_t)(i-1));auto* l=lv_label_create(b);lv_label_set_text(l,controls[i]);lv_obj_center(l);}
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
void loop(){menu.update();lv_timer_handler();delay(1);}
