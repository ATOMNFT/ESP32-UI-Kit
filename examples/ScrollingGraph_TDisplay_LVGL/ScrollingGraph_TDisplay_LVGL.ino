// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT #005 - Scrolling Graph LVGL library example (v1.0.4 source)
 * ESP32 Arduino 2.0.10 / 3.x targets; TFT_eSPI 2.5.x; LVGL 9.0.0 / 9.x.
 * Enable LV_USE_LABEL and RGB565 in lv_conf.h.
 * CYD ILI9341: MOSI13 MISO12 SCLK14 CS15 DC2 RST-1 BL21.
 * Original TTGO ST7789: MOSI19 SCLK18 CS5 DC16 RST23 BL4.
 * Target: Original TTGO T-Display (240 x 135 landscape). USE_TTGO selects backlight only.
 * No touch or network required. All widget calls on LVGL UI thread.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <math.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>
#if LVGL_VERSION_MAJOR != 9
#error LVGL v9 required
#endif
#define USE_TTGO 1
TFT_eSPI tft;

// ---- Reusable library widget ----
ATOMNFT::LVGL::ScrollingGraph graph;

// ---- Display adapter: RGB565 partial buffer, no full-screen sprite ----
alignas(4) static uint16_t buffer[320*10];
static void flush(lv_display_t* d,const lv_area_t* a,uint8_t* pixels){
  tft.startWrite();tft.setAddrWindow(a->x1,a->y1,a->x2-a->x1+1,a->y2-a->y1+1);
  tft.pushColors(reinterpret_cast<uint16_t*>(pixels),(a->x2-a->x1+1)*(a->y2-a->y1+1),true);tft.endWrite();lv_display_flush_ready(d);
}
static uint32_t tick(){return millis();}
static bool ready=false;
static bool displayReady=false;
static uint32_t lastSample=0;
void setup();
void loop();
void setup(){
  Serial.begin(115200);tft.init();tft.setRotation(1);const int bl=USE_TTGO?4:21;pinMode(bl,OUTPUT);digitalWrite(bl,HIGH);
  Serial.printf("Display: %d x %d\n",tft.width(),tft.height());
  tft.fillScreen(TFT_BLACK);
  Serial.printf("Before LVGL: heap=%u largest=%u\n",(unsigned)ESP.getFreeHeap(),(unsigned)ESP.getMaxAllocHeap());
  Serial.println("LVGL: init");lv_init();Serial.println("LVGL: init OK");
  lv_tick_set_cb(tick);Serial.printf("LVGL version: %d.%d.%d\n", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
  lv_mem_monitor_t mem; lv_mem_monitor(&mem); Serial.printf("LVGL pool: free=%u largest=%u\n", (unsigned)mem.free_size, (unsigned)mem.free_biggest_size);
  Serial.println("LVGL: creating display");
  auto* d=lv_display_create(tft.width(),tft.height());if(!d){Serial.println("LVGL: display allocation failed");return;}
  Serial.println("LVGL: display created");
  lv_display_set_color_format(d,LV_COLOR_FORMAT_RGB565);Serial.println("LVGL: color format OK");
  lv_display_set_buffers(d,buffer,nullptr,sizeof(buffer),LV_DISPLAY_RENDER_MODE_PARTIAL);Serial.println("LVGL: buffers OK");
  lv_display_set_flush_cb(d,flush);Serial.println("LVGL: flush callback OK");
  displayReady=true;Serial.println("LVGL: display ready");
  auto* screen=lv_screen_active();lv_obj_set_style_bg_color(screen,lv_color_hex(0x0B111B),0);lv_obj_remove_flag(screen,LV_OBJ_FLAG_SCROLLABLE);
  auto* title=lv_label_create(screen);lv_label_set_text(title,"#005 Scrolling Graph");lv_obj_set_style_text_color(title,lv_color_hex(0xFFFFFF),0);lv_obj_set_pos(title,4,2);
  Serial.println("LVGL: rendering title");lv_refr_now(d);Serial.println("LVGL: title rendered");
  ready=graph.begin(screen,4,24,tft.width()-8,tft.height()-28);Serial.printf("Graph init: %s; free heap: %u\n",ready?"OK":"FAILED",(unsigned)ESP.getFreeHeap());
}
// ---- Synthetic telemetry; replace with actual sensor readings ----
void loop(){
  uint32_t now=millis();if(ready){uint32_t interval=graph.style.sampleMs?graph.style.sampleMs:1;if(uint32_t(now-lastSample)>=interval){lastSample=now;graph.push(50+25*sinf(float(now%20000)*0.0006283185f)+float(random(-5,6)));}graph.update(millis());}
  if(displayReady)lv_timer_handler();
  delay(2);
}
