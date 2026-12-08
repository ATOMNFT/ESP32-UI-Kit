#pragma once
#include <lvgl.h>
namespace ATOMNFT { namespace LVGL {
struct ToggleStyle {
 uint32_t on=0x12b981,off=0x425366,knob=0xffffff,text=0xffffff;
 uint16_t duration=180;
};
class AnimatedToggle {
 lv_obj_t* root=nullptr;lv_obj_t* sw=nullptr;
 void (*callback)(bool)=nullptr;
 static void event(lv_event_t* e){
   auto* self=static_cast<AnimatedToggle*>(lv_event_get_user_data(e));
   if(lv_event_get_code(e)==LV_EVENT_DELETE){self->root=nullptr;self->sw=nullptr;return;}
   if(self->callback)self->callback(self->value());
 }
 public:
 ToggleStyle style;
 AnimatedToggle()=default;
 AnimatedToggle(const AnimatedToggle&)=delete;
 AnimatedToggle& operator=(const AnimatedToggle&)=delete;
 ~AnimatedToggle(){end();}
 bool begin(lv_obj_t* parent,int x,int y,int width,int height,const char* label,bool initial=false){
   end();if(!parent||height<20||width<height*3)return false;
   root=lv_obj_create(parent);lv_obj_remove_style_all(root);
   lv_obj_set_pos(root,x,y);lv_obj_set_size(root,width,height);
   lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
   lv_obj_add_event_cb(root,event,LV_EVENT_DELETE,this);
   auto* text=lv_label_create(root);lv_label_set_text(text,label?label:"");
   lv_obj_set_style_text_color(text,lv_color_hex(style.text),0);
   lv_obj_align(text,LV_ALIGN_LEFT_MID,4,0);
   sw=lv_switch_create(root);lv_obj_set_size(sw,height*2,height-4);
   lv_obj_align(sw,LV_ALIGN_RIGHT_MID,0,0);
   lv_obj_set_style_bg_color(sw,lv_color_hex(style.off),LV_PART_MAIN);
   lv_obj_set_style_bg_color(sw,lv_color_hex(style.on),LV_PART_INDICATOR|LV_STATE_CHECKED);
   lv_obj_set_style_bg_color(sw,lv_color_hex(style.knob),LV_PART_KNOB);
   lv_obj_set_style_anim_duration(sw,style.duration,0);
   setValue(initial,false);
   lv_obj_add_event_cb(sw,event,LV_EVENT_VALUE_CHANGED,this);
   return true;
 }
 bool value()const{return sw&&lv_obj_has_state(sw,LV_STATE_CHECKED);}
 void onChange(void(*cb)(bool)){callback=cb;}
 void setValue(bool v,bool notify=true){
   if(!sw||v==value())return;
   if(v)lv_obj_add_state(sw,LV_STATE_CHECKED);else lv_obj_remove_state(sw,LV_STATE_CHECKED);
   if(notify&&callback)callback(v);
 }
 void end(){if(root)lv_obj_delete(root);root=nullptr;sw=nullptr;}
};
}}
