// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* ATOMNFT ESP32 UI Kit #006 - Slider LVGL library example (standalone v1.0.0 source)
 * CYD ESP32-2432S028R, 320x240 landscape
 * Targets: LVGL 9.0.0, TFT_eSPI 2.5.43, XPT2046_Touchscreen 1.4,
 * Arduino ESP32 core 2.0.17. Use existing working TFT_eSPI and lv_conf.h.
 * Integrated example: standalone hardware passed; integrated retest pending.
 */
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>
#if LVGL_VERSION_MAJOR != 9
#error This example requires LVGL 9.x
#endif

// ---- Board configuration (same as tested TFT version) ----
constexpr int SLIDER_TOUCH_CS=33, SLIDER_TOUCH_CLK=25;
constexpr int SLIDER_TOUCH_MISO=39, SLIDER_TOUCH_MOSI=32;
constexpr int SLIDER_BACKLIGHT=21;
constexpr int RAW_X0=200, RAW_X1=3700, RAW_Y0=240, RAW_Y1=3800;
constexpr bool SWAP_AXES=false, LOG_RAW=false;
constexpr int SCREEN_W=320, SCREEN_H=240;
TFT_eSPI tft;
SPIClass touchSPI(VSPI);
XPT2046_Touchscreen touch(SLIDER_TOUCH_CS);

// ---- LVGL display and input adapters ----
// Partial RGB565 buffer: 12,800 bytes, no full framebuffer required.
alignas(4) static uint16_t drawBuffer[SCREEN_W*20];
static void flushDisplay(lv_display_t *display,const lv_area_t *area,uint8_t *pixels){
  uint32_t w=area->x2-area->x1+1, h=area->y2-area->y1+1;
  tft.startWrite();
  tft.setAddrWindow(area->x1,area->y1,w,h);
  tft.pushColors(reinterpret_cast<uint16_t*>(pixels),w*h,true);
  tft.endWrite();
  lv_display_flush_ready(display);
}
static void readTouch(lv_indev_t *,lv_indev_data_t *data){
  static lv_point_t last={0,0};
  if(touch.touched()){
    TS_Point p=touch.getPoint();
    if(LOG_RAW) Serial.printf("raw %d %d\n",p.x,p.y);
    int rx=SWAP_AXES?p.y:p.x, ry=SWAP_AXES?p.x:p.y;
    last.x=constrain(map(rx,RAW_X0,RAW_X1,0,SCREEN_W-1),0,SCREEN_W-1);
    last.y=constrain(map(ry,RAW_Y0,RAW_Y1,0,SCREEN_H-1),0,SCREEN_H-1);
    data->state=LV_INDEV_STATE_PRESSED;
  } else data->state=LV_INDEV_STATE_RELEASED;
  data->point=last;
}
static uint32_t tickMillis(){return millis();}

// ---- Demo screen ----
ATOMNFT::LVGL::Slider slider;
bool displayReady=false;
static void printLevel(int value){Serial.printf("Level: %d\n",value);}
void setup(){
  Serial.begin(115200);
  pinMode(SLIDER_BACKLIGHT,OUTPUT); digitalWrite(SLIDER_BACKLIGHT,HIGH);
  tft.init(); tft.setRotation(1); tft.fillScreen(TFT_BLACK);
  touchSPI.begin(SLIDER_TOUCH_CLK,SLIDER_TOUCH_MISO,SLIDER_TOUCH_MOSI,SLIDER_TOUCH_CS);
  touch.begin(touchSPI); touch.setRotation(1);
  lv_init(); lv_tick_set_cb(tickMillis);
  lv_display_t *display=lv_display_create(SCREEN_W,SCREEN_H);
  if(!display){Serial.println("Display allocation failed");return;}
  lv_display_set_color_format(display,LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(display,drawBuffer,nullptr,sizeof(drawBuffer),LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display,flushDisplay);
  displayReady=true;
  lv_indev_t *input=lv_indev_create();
  if(!input){Serial.println("Input allocation failed");return;}
  lv_indev_set_type(input,LV_INDEV_TYPE_POINTER);
  lv_indev_set_display(input,display); lv_indev_set_read_cb(input,readTouch);
  lv_obj_t *screen=lv_screen_active();
  lv_obj_set_style_bg_color(screen,lv_color_hex(0x101418),0);
  lv_obj_remove_flag(screen,LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *title=lv_label_create(screen);
  lv_label_set_text(title,"ATOMNFT | Touch Slider");
  lv_obj_set_style_text_color(title,lv_color_hex(0xFFFFFF),0);
  lv_obj_align(title,LV_ALIGN_TOP_LEFT,16,10);
  lv_obj_t *subtitle=lv_label_create(screen);
  lv_label_set_text(subtitle,"LVGL v9");
  lv_obj_set_style_text_color(subtitle,lv_color_hex(0x8C959F),0);
  lv_obj_align(subtitle,LV_ALIGN_TOP_LEFT,16,32);
  if(!slider.begin(screen,15,64,290,137,0,100,5,50,"%",true)){Serial.println("Slider init failed");return;}
  slider.onChange(printLevel); printLevel(slider.getValue());
  lv_obj_t *footer=lv_label_create(screen);
  lv_label_set_text(footer,"Drag to adjust in 5% steps");
  lv_obj_set_style_text_color(footer,lv_color_hex(0x8C959F),0);
  lv_obj_align(footer,LV_ALIGN_BOTTOM_MID,0,-8);
}

// ---- Nonblocking LVGL service ----
void loop(){
  if(displayReady)lv_timer_handler();
  delay(1); // Yield to ESP32 scheduler; no animation wait loops.
}
