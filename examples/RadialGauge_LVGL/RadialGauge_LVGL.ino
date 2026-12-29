// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT #003 LVGL v9 gauge, CYD TFT_eSPI ILI9341 320x240 landscape.
 * For other boards, replace only the display flush driver and resolution.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>
TFT_eSPI tft;
ATOMNFT::LVGL::RadialGauge gauge;
static uint16_t buffer[320*20];
void flushDisplay(lv_display_t* d,const lv_area_t* a,uint8_t* pixels){
 tft.startWrite();
 tft.setAddrWindow(a->x1,a->y1,a->x2-a->x1+1,a->y2-a->y1+1);
 tft.pushColors(reinterpret_cast<uint16_t*>(pixels),(a->x2-a->x1+1)*(a->y2-a->y1+1),true);
 tft.endWrite();lv_display_flush_ready(d);
}
uint32_t tickMs(){return millis();}
void setup(){
 pinMode(21,OUTPUT);digitalWrite(21,HIGH);tft.init();tft.setRotation(1);
 lv_init();lv_tick_set_cb(tickMs);
 lv_display_t* display=lv_display_create(320,240);
 lv_display_set_color_format(display,LV_COLOR_FORMAT_RGB565);
 lv_display_set_buffers(display,buffer,nullptr,sizeof(buffer),LV_DISPLAY_RENDER_MODE_PARTIAL);
 lv_display_set_flush_cb(display,flushDisplay);
 lv_obj_set_style_bg_color(lv_screen_active(),lv_color_hex(0x0b111b),0);
 gauge.begin(lv_screen_active(),180,"%");
 gauge.setRange(0,100);gauge.model.setThresholds(65,85);
}
void loop(){
 static uint32_t last=0;static int value=0;
 if(uint32_t(millis()-last)>=1000){last=millis();value=(value+17)%101;gauge.setValue(value);}
 gauge.update();lv_timer_handler();delay(1);
}
