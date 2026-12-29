// Flex_ESP32_UI_Kit | Created by ATOMNFT
// #004 CYD LVGL v9 toast demo. RGB565 partial buffer.
#include <Flex_ESP32_UI_Kit_LVGL.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <SPI.h>
using ATOMNFT::ToastKind;
TFT_eSPI tft; SPIClass touchSPI(VSPI); XPT2046_Touchscreen touch(33);
ATOMNFT::LVGL::ToastQueue toasts;
static uint16_t buffer[320*20];
void setup();
void loop();
static void flush(lv_display_t* display,const lv_area_t* a,uint8_t* pixels){
 tft.startWrite();tft.setAddrWindow(a->x1,a->y1,a->x2-a->x1+1,a->y2-a->y1+1);tft.pushColors(reinterpret_cast<uint16_t*>(pixels),(a->x2-a->x1+1)*(a->y2-a->y1+1),true);tft.endWrite();lv_display_flush_ready(display);
}
static void readTouch(lv_indev_t*,lv_indev_data_t* data){
 if(touch.touched()){TS_Point p=touch.getPoint();data->point.x=constrain(map(p.x,227,3450,0,319),0,319);data->point.y=constrain(map(p.y,289,3469,0,239),0,239);data->state=LV_INDEV_STATE_PRESSED;}else data->state=LV_INDEV_STATE_RELEASED;
}
static uint32_t tick(){return millis();}
static void button(lv_event_t* e){int i=(intptr_t)lv_event_get_user_data(e);const char* msgs[]={"Network scan started","Settings saved","Battery level low","Connection failed"};if(!toasts.push(static_cast<ToastKind>(i),msgs[i]))Serial.println("Toast queue full");}
void setup(){
 Serial.begin(115200);tft.init();tft.setRotation(1);pinMode(21,OUTPUT);digitalWrite(21,HIGH);touchSPI.begin(25,39,32,33);touch.begin(touchSPI);touch.setRotation(1);
 lv_init();lv_tick_set_cb(tick);auto* display=lv_display_create(320,240);lv_display_set_color_format(display,LV_COLOR_FORMAT_RGB565);lv_display_set_buffers(display,buffer,nullptr,sizeof(buffer),LV_DISPLAY_RENDER_MODE_PARTIAL);lv_display_set_flush_cb(display,flush);
 auto* input=lv_indev_create();lv_indev_set_type(input,LV_INDEV_TYPE_POINTER);lv_indev_set_read_cb(input,readTouch);
 auto* screen=lv_screen_active();lv_obj_set_style_bg_color(screen,lv_color_hex(0x0B111B),0);auto* title=lv_label_create(screen);lv_label_set_text(title,"Toast notification demo");lv_obj_set_style_text_color(title,lv_color_hex(0xFFFFFF),0);lv_obj_set_pos(title,12,75);
 const char* names[]={"Info","Success","Warning","Error"};for(int i=0;i<4;i++){auto* b=lv_button_create(screen);lv_obj_set_size(b,140,42);lv_obj_set_pos(b,12+(i%2)*150,110+(i/2)*52);auto* label=lv_label_create(b);lv_label_set_text(label,names[i]);lv_obj_center(label);lv_obj_add_event_cb(b,button,LV_EVENT_CLICKED,(void*)(intptr_t)i);}
 if(toasts.begin(screen))toasts.push(ToastKind::Info,"Tap a button to queue a toast");
}
void loop(){toasts.update(millis());lv_timer_handler();delay(2);}
