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
struct Item{const char* icon;const char* label;};
const Item items[]={{"D","Dashboard"},{"W","WiFi Scanner"},{"B","Bluetooth"},{"S","System Status"},{"T","Telemetry"},{"F","Storage"},{"*","Settings"}};
constexpr int COUNT=sizeof(items)/sizeof(items[0]),VISIBLE=4,TOP=34,ROW=42;
ATOMNFT::MenuModel nav(COUNT,VISIBLE);
static uint16_t drawBuffer[320*20];
static lv_obj_t* viewport=nullptr;
static lv_obj_t* rows[COUNT];
static int lastSelected=-1,lastFirst=-1;
void activated(int i){Serial.printf("Activated: %s\n",items[i].label);}
void menuUp(){nav.move(-1);}
void menuDown(){nav.move(1);}
void menuSelect(){nav.activate();}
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
void rowClick(lv_event_t* e){nav.select((int)(intptr_t)lv_event_get_user_data(e));nav.activate();}
void footerClick(lv_event_t* e){
 int d=(int)(intptr_t)lv_event_get_user_data(e);
 if(d==0)menuSelect();else nav.move(d);
}
void syncMenu(){
 if(nav.selected==lastSelected&&nav.first==lastFirst)return;
 for(int i=0;i<COUNT;i++)lv_obj_set_style_bg_color(rows[i],lv_color_hex(i==nav.selected?0x087ca7:0x172230),0);
 lv_obj_scroll_to_y(viewport,nav.first*ROW,LV_ANIM_ON);
 lastSelected=nav.selected;lastFirst=nav.first;
}
void createMenu(){
 lv_obj_t* root=lv_screen_active();
 lv_obj_set_style_bg_color(root,lv_color_hex(0x0b111b),0);lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
 lv_obj_t* title=lv_label_create(root);lv_label_set_text(title,"MAIN MENU");lv_obj_set_pos(title,10,8);
 lv_obj_set_style_text_color(title,lv_color_white(),0);
 viewport=lv_obj_create(root);lv_obj_remove_style_all(viewport);
 lv_obj_set_pos(viewport,8,TOP);lv_obj_set_size(viewport,306,ROW*VISIBLE);
 lv_obj_add_flag(viewport,LV_OBJ_FLAG_SCROLLABLE);
 lv_obj_set_scroll_dir(viewport,LV_DIR_VER);
 lv_obj_set_scrollbar_mode(viewport,LV_SCROLLBAR_MODE_ON);
 for(int i=0;i<COUNT;i++){
   rows[i]=lv_button_create(viewport);
   lv_obj_set_pos(rows[i],0,i*ROW+2);lv_obj_set_size(rows[i],294,ROW-4);
   lv_obj_set_style_radius(rows[i],7,0);lv_obj_set_style_shadow_width(rows[i],0,0);
   lv_obj_add_event_cb(rows[i],rowClick,LV_EVENT_CLICKED,(void*)(intptr_t)i);
   lv_obj_t* label=lv_label_create(rows[i]);
   lv_label_set_text_fmt(label,"%s  %s  >",items[i].icon,items[i].label);
   lv_obj_set_style_text_color(label,lv_color_white(),0);
   lv_obj_align(label,LV_ALIGN_LEFT_MID,0,0);
 }
 const char* controls[]={"UP","SELECT","DOWN"};
 for(int i=0;i<3;i++){
   lv_obj_t* btn=lv_button_create(root);lv_obj_set_pos(btn,8+i*104,207);
   lv_obj_set_size(btn,96,30);
   lv_obj_add_event_cb(btn,footerClick,LV_EVENT_CLICKED,(void*)(intptr_t)(i-1));
   lv_obj_t* label=lv_label_create(btn);lv_label_set_text(label,controls[i]);lv_obj_center(label);
 }
 lv_obj_update_layout(root);syncMenu();
}
uint32_t ticks(){return millis();}
void setup(){
 Serial.begin(115200);pinMode(21,OUTPUT);digitalWrite(21,HIGH);
 tft.init();tft.setRotation(1);touchBus.begin(25,39,32,33);touch.begin(touchBus);touch.setRotation(1);
 nav.onActivate=activated;
 lv_init();lv_tick_set_cb(ticks);
 lv_display_t* d=lv_display_create(320,240);
 lv_display_set_color_format(d,LV_COLOR_FORMAT_RGB565);
 lv_display_set_buffers(d,drawBuffer,nullptr,sizeof(drawBuffer),LV_DISPLAY_RENDER_MODE_PARTIAL);
 lv_display_set_flush_cb(d,flushDisplay);
 lv_indev_t* indev=lv_indev_create();lv_indev_set_type(indev,LV_INDEV_TYPE_POINTER);
 lv_indev_set_display(indev,d);lv_indev_set_read_cb(indev,readPointer);
 createMenu();
}
void loop(){syncMenu();lv_timer_handler();delay(1);}
