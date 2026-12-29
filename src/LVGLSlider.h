#pragma once
#include <Arduino.h>
#include <lvgl.h>
#include "SliderModel.h"
#if LVGL_VERSION_MAJOR != 9
#error LVGL v9 required
#endif

namespace ATOMNFT { namespace LVGL {

// ---- Configurable RGB888 styling ----
struct SliderStyle {
  uint32_t bg=0x101418, panel=0x1B222A, track=0x414B55, fill=0x00DBEA;
  uint32_t knob=0xFFFFFF, text=0xFFFFFF, muted=0xA0AAB5;
};
inline const lv_font_t *sliderValueFont() {
#if LV_FONT_MONTSERRAT_24
  return &lv_font_montserrat_24;
#elif LV_FONT_MONTSERRAT_20
  return &lv_font_montserrat_20;
#else
  return LV_FONT_DEFAULT; // Avoid requiring additional enabled fonts.
#endif
}

// ---- Reusable native LVGL slider widget ----
// Keep the widget instance alive while its LVGL objects exist.
class Slider {
public:
  using ChangeCallback=void (*)(int);
private:
  SliderValue value_;
  lv_obj_t *panel_=nullptr,*slider_=nullptr,*label_=nullptr;
  ChangeCallback callback_=nullptr;
  const char *unit_="%";
  bool syncing_=false;
  void refreshLabel() { lv_label_set_text_fmt(label_,"%d%s",value_.getValue(),unit_); }
  void refresh(bool animate) {
    if (!slider_) return;
    refreshLabel();
    syncing_=true;
    lv_slider_set_value(slider_,value_.getValue(),animate ? LV_ANIM_ON : LV_ANIM_OFF);
    syncing_=false;
  }
  // ---- Native pointer callback and object lifetime ----
  static void changed(lv_event_t *e) {
    auto *self=static_cast<Slider*>(lv_event_get_user_data(e));
    if(self->syncing_||!self->slider_) return;
    int raw=lv_slider_get_value(self->slider_);
    bool different=self->value_.setValue(raw);
    if(raw!=self->getValue()) self->refresh(false);
    else if(different) self->refreshLabel();
    if(different&&self->callback_) self->callback_(self->getValue());
  }
  static void deleted(lv_event_t *e) {
    auto *self=static_cast<Slider*>(lv_event_get_user_data(e));
    self->panel_=self->slider_=self->label_=nullptr;
  }
public:
  SliderStyle style;
  Slider()=default;
  Slider(const Slider&)=delete;
  Slider& operator=(const Slider&)=delete;
  // Call end() on the LVGL thread before destroying the C++ instance.
  void end(){if(panel_)lv_obj_delete(panel_);}
  bool begin(lv_obj_t *parent,int x,int y,int w,int h,int lo=0,int hi=100,
             int step=5,int initial=50,const char *unit="%",bool touch=true) {
    end();
    if(!parent||x<0||y<0||w<100||h<78||hi<=lo||step<=0||!unit)return false;
    value_=SliderValue(lo,hi,step);unit_=unit;
    value_.setValue(initial);
    panel_=lv_obj_create(parent);
    if(!panel_)return false;
    lv_obj_add_event_cb(panel_,deleted,LV_EVENT_DELETE,this);
    lv_obj_set_pos(panel_,x,y); lv_obj_set_size(panel_,w,h);
    lv_obj_remove_flag(panel_,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(panel_,0,0);
    lv_obj_set_style_border_width(panel_,0,0);
    lv_obj_set_style_radius(panel_,8,0);
    lv_obj_set_style_bg_color(panel_,lv_color_hex(style.panel),0);
    label_=lv_label_create(panel_);
    if(!label_){end();return false;}
    lv_obj_set_style_text_color(label_,lv_color_hex(style.text),0);
    lv_obj_set_style_text_font(label_,sliderValueFont(),0);
    lv_obj_align(label_,LV_ALIGN_TOP_MID,0,h>=120?24:4);
    slider_=lv_slider_create(panel_);
    if(!slider_){end();return false;}
    lv_obj_set_size(slider_,w-30,8);
    lv_obj_align(slider_,LV_ALIGN_TOP_MID,0,h>=120?h/2+7:39);
    lv_slider_set_range(slider_,value_.minimum(),value_.maximum());
    if(!touch) lv_obj_remove_flag(slider_,LV_OBJ_FLAG_CLICKABLE);
    else {lv_obj_set_ext_click_area(slider_,14);lv_obj_add_event_cb(slider_,changed,LV_EVENT_VALUE_CHANGED,this);}
    lv_obj_set_style_bg_color(slider_,lv_color_hex(style.track),LV_PART_MAIN);
    lv_obj_set_style_bg_color(slider_,lv_color_hex(style.fill),LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(slider_,lv_color_hex(style.knob),LV_PART_KNOB);
    lv_obj_set_style_pad_all(slider_,4,LV_PART_KNOB);
    lv_obj_set_style_anim_duration(slider_,90,0);
    lv_obj_t *left=lv_label_create(panel_),*right=lv_label_create(panel_);
    if(!left||!right){end();return false;}
    lv_label_set_text_fmt(left,"%d%s",value_.minimum(),unit_);
    lv_label_set_text_fmt(right,"%d%s",value_.maximum(),unit_);
    lv_obj_set_style_text_color(left,lv_color_hex(style.muted),0);
    lv_obj_set_style_text_color(right,lv_color_hex(style.muted),0);
    lv_obj_align(left,LV_ALIGN_BOTTOM_LEFT,15,-5);
    lv_obj_align(right,LV_ALIGN_BOTTOM_RIGHT,-15,-5);
    refresh(false);
    return true;
  }
  int getValue() const { return value_.getValue(); }
  void onChange(ChangeCallback cb) { callback_=cb; }
  bool setValue(int v,bool animate=true) {
    if (!value_.setValue(v)) return false;
    refresh(animate); if (callback_) callback_(getValue()); return true;
  }
  bool adjust(int direction) {
    if (!value_.adjust(direction)) return false;
    refresh(true); if (callback_) callback_(getValue()); return true;
  }
};

}} // namespace ATOMNFT::LVGL
