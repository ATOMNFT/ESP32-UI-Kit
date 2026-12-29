// Flex_ESP32_UI_Kit | Created by ATOMNFT
/*
 * ATOMNFT ESP32 UI Kit #006 - TTGO T-Display Slider LVGL library example (standalone v1.0.0 source)
 * Original ESP32 TTGO T-Display, ST7789 240x135, landscape.
 * Targets: LVGL 9.0.0, TFT_eSPI 2.5.43, Arduino ESP32 core 2.0.17.
 * Use existing working lv_conf.h and TFT_eSPI Setup25 or equivalent.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>
#if LVGL_VERSION_MAJOR != 9
#error This example requires LVGL 9.x
#endif

// ---- Board and demo configuration ----
constexpr int SLIDER_DEC_PIN=0, SLIDER_INC_PIN=35, SLIDER_BL_PIN=4;
constexpr int SLIDER_ROTATION=1, SCREEN_W=240, SCREEN_H=135;
constexpr int SLIDER_MIN=0, SLIDER_MAX=100, SLIDER_STEP=5, SLIDER_INITIAL=50;
constexpr uint32_t BUTTON_DEBOUNCE=25, BUTTON_HOLD=400, BUTTON_REPEAT=100;
constexpr const char *SLIDER_UNIT="%";
TFT_eSPI tft;

// ---- LVGL display adapter (same RGB565 transfer as tested CYD) ----
alignas(4) static uint16_t drawBuffer[SCREEN_W*20]; // 9600 bytes
static void flushDisplay(lv_display_t *display,const lv_area_t *area,uint8_t *pixels) {
  uint32_t w=area->x2-area->x1+1, h=area->y2-area->y1+1;
  tft.startWrite();
  tft.setAddrWindow(area->x1,area->y1,w,h);
  tft.pushColors(reinterpret_cast<uint16_t*>(pixels),w*h,true);
  tft.endWrite();
  lv_display_flush_ready(display);
}
static uint32_t tickMillis() { return millis(); }

// ---- Demo screen and button input ----

ATOMNFT::LVGL::Slider slider;
bool displayReady=false,sliderReady=false;
ATOMNFT::SliderButtons buttons(BUTTON_DEBOUNCE,BUTTON_HOLD,BUTTON_REPEAT);
static void printLevel(int v) { Serial.printf("Level: %d\n",v); }
static bool decPressed() { return digitalRead(SLIDER_DEC_PIN)==LOW; }
static bool incPressed() { return digitalRead(SLIDER_INC_PIN)==LOW; }

void setup() {
  Serial.begin(115200);
  pinMode(SLIDER_DEC_PIN,INPUT_PULLUP);
  pinMode(SLIDER_INC_PIN,INPUT); // GPIO35 has no internal pull-up; board supplies one.
  pinMode(SLIDER_BL_PIN,OUTPUT); digitalWrite(SLIDER_BL_PIN,HIGH);
  tft.init(); tft.setRotation(SLIDER_ROTATION); tft.fillScreen(TFT_BLACK);
  digitalWrite(SLIDER_BL_PIN,HIGH);
  Serial.printf("Display: %d x %d\n",tft.width(),tft.height());
  if (tft.width()!=SCREEN_W || tft.height()!=SCREEN_H) {
    Serial.println("Check TFT_eSPI T-Display setup and rotation.");
    return;
  }
  lv_init(); lv_tick_set_cb(tickMillis);
  lv_display_t *display=lv_display_create(SCREEN_W,SCREEN_H);
  if(!display){Serial.println("Display allocation failed");return;}
  lv_display_set_color_format(display,LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(display,drawBuffer,nullptr,sizeof(drawBuffer),LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display,flushDisplay);
  displayReady=true;
  lv_obj_t *screen=lv_screen_active();
  lv_obj_set_style_bg_color(screen,lv_color_hex(slider.style.bg),0);
  lv_obj_remove_flag(screen,LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *title=lv_label_create(screen);
  lv_label_set_text(title,"ATOMNFT | Slider LVGL");
  lv_obj_set_style_text_color(title,lv_color_hex(slider.style.text),0);
  lv_obj_align(title,LV_ALIGN_TOP_LEFT,8,3);
  sliderReady=slider.begin(screen,8,23,224,88,SLIDER_MIN,SLIDER_MAX,SLIDER_STEP,SLIDER_INITIAL,SLIDER_UNIT,false);
  if(!sliderReady){Serial.println("Slider init failed");return;}
  slider.onChange(printLevel);
  lv_obj_t *left=lv_label_create(screen),*right=lv_label_create(screen);
  lv_label_set_text(left,"- GPIO 0"); lv_label_set_text(right,"GPIO 35 +");
  lv_obj_set_style_text_color(left,lv_color_hex(slider.style.text),0);
  lv_obj_set_style_text_color(right,lv_color_hex(slider.style.text),0);
  lv_obj_align(left,LV_ALIGN_BOTTOM_LEFT,8,-3);
  lv_obj_align(right,LV_ALIGN_BOTTOM_RIGHT,-8,-3);
  buttons.begin(decPressed(),incPressed(),millis());
  Serial.printf("Draw buffer: %u bytes\n",unsigned(sizeof(drawBuffer)));
  printLevel(slider.getValue());
}

// ---- Nonblocking LVGL service ----
void loop() {
  if (!displayReady) { delay(10); return; }
  const int direction=buttons.update(decPressed(),incPressed(),millis());
  if (sliderReady && direction) slider.adjust(direction);
  lv_timer_handler();
  delay(1);
}
