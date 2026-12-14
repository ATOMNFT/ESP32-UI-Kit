#pragma once
#include <lvgl.h>
#include "ToastModel.h"
namespace ATOMNFT { namespace LVGL {
struct ToastStyle { uint32_t surface=0x172230,text=0xFFFFFF,colors[4]={0x38BDF8,0x22C55E,0xF59E0B,0xEF4444}; int width=288,height=48,top=8; uint32_t animation=220; };
class ToastQueue {
 ToastStyle s; ToastModel model; lv_obj_t *panel=nullptr,*heading=nullptr,*body=nullptr;
 static void clicked(lv_event_t* e){static_cast<ToastQueue*>(lv_event_get_user_data(e))->dismiss(millis());}
 static void deleted(lv_event_t* e){auto* self=static_cast<ToastQueue*>(lv_event_get_user_data(e));self->panel=self->heading=self->body=nullptr;self->model.clear();}
public:
 explicit ToastQueue(ToastStyle style=ToastStyle()):s(style){}
 ToastQueue(const ToastQueue&)=delete;ToastQueue& operator=(const ToastQueue&)=delete;
 // Destroy on the UI thread, before LVGL shutdown.
 ~ToastQueue(){end();}
 bool begin(lv_obj_t* p){end();if(!p||s.width<100||s.height<40||s.top<0)return false;
  panel=lv_obj_create(p);lv_obj_set_size(panel,s.width,s.height);lv_obj_set_style_bg_color(panel,lv_color_hex(s.surface),0);lv_obj_set_style_border_width(panel,0,0);lv_obj_set_style_radius(panel,7,0);lv_obj_set_style_pad_all(panel,0,0);lv_obj_clear_flag(panel,LV_OBJ_FLAG_SCROLLABLE);lv_obj_add_flag(panel,LV_OBJ_FLAG_CLICKABLE);
  heading=lv_label_create(panel);body=lv_label_create(panel);lv_obj_set_pos(heading,12,3);lv_obj_set_pos(body,12,23);lv_obj_set_width(body,s.width-24);lv_label_set_long_mode(body,LV_LABEL_LONG_CLIP);lv_obj_set_style_text_color(body,lv_color_hex(s.text),0);
  lv_obj_add_event_cb(panel,clicked,LV_EVENT_CLICKED,this);lv_obj_add_event_cb(panel,deleted,LV_EVENT_DELETE,this);lv_obj_add_flag(panel,LV_OBJ_FLAG_HIDDEN);return true;
 }
 void end(){if(panel)lv_obj_delete(panel);model.clear();}
 bool push(ToastKind k,const char* msg,uint32_t hold=2500){return panel&&model.push(k,msg,hold);}
 uint8_t pending() const{return model.pending();}
 void dismiss(uint32_t now){model.dismiss(now);}
 void update(uint32_t now){if(!panel)return;
  bool fresh=model.advance(now,s.animation?s.animation:1);
  if(fresh){auto &i=model.item();lv_label_set_text(heading,ToastModel::title(i.kind));lv_obj_set_style_text_color(heading,lv_color_hex(s.colors[static_cast<unsigned>(i.kind)]),0);lv_label_set_text(body,i.message);lv_obj_move_foreground(panel);lv_obj_remove_flag(panel,LV_OBJ_FLAG_HIDDEN);}
  if(model.phase()==ToastModel::Idle){lv_obj_add_flag(panel,LV_OBJ_FLAG_HIDDEN);return;}
  int offset=lroundf((s.height+s.top)*model.hiddenFraction(now,s.animation));lv_obj_align(panel,LV_ALIGN_TOP_MID,0,s.top-offset);
 }
};
}}
