#pragma once
#include <lvgl.h>
#include <new>
#include "MenuItem.h"
#include "MenuModel.h"
namespace ATOMNFT { namespace LVGL {
struct MenuStyle {
 uint32_t row=0x172230,selected=0x087ca7,text=0xffffff;
 uint8_t radius=7;
 bool animate=true;
};
class NavigationMenu {
 const MenuItem* items;int count,visible,rowHeight=42;
 MenuModel nav;lv_obj_t* viewport=nullptr;lv_obj_t** rows=nullptr;
 int lastSelected=-1,lastFirst=-1;
 static void event(lv_event_t* e){
   auto* self=static_cast<NavigationMenu*>(lv_event_get_user_data(e));
   if(lv_event_get_code(e)==LV_EVENT_DELETE){self->viewport=nullptr;return;}
   auto* target=static_cast<lv_obj_t*>(lv_event_get_current_target(e));
   for(int i=0;i<self->count;i++)if(self->rows[i]==target){self->select(i);self->activate();return;}
 }
 public:
 MenuStyle style;
 NavigationMenu(const MenuItem* list,int n,int shown=4):items(list),count(n),visible(shown>0?shown:1),nav(n,visible){}
 NavigationMenu(const NavigationMenu&)=delete;
 NavigationMenu& operator=(const NavigationMenu&)=delete;
 ~NavigationMenu(){end();}
 bool begin(lv_obj_t* parent,int x,int y,int width,int height){
   end();if(!parent||!items||count<=0||width<80||height<20)return false;
   rows=new(std::nothrow) lv_obj_t*[count];if(!rows)return false;
   rowHeight=height;
   viewport=lv_obj_create(parent);lv_obj_remove_style_all(viewport);
   lv_obj_set_pos(viewport,x,y);lv_obj_set_size(viewport,width,rowHeight*visible);
   lv_obj_add_flag(viewport,LV_OBJ_FLAG_SCROLLABLE);
   lv_obj_set_scroll_dir(viewport,LV_DIR_VER);
   lv_obj_set_scrollbar_mode(viewport,LV_SCROLLBAR_MODE_ON);
   lv_obj_add_event_cb(viewport,event,LV_EVENT_DELETE,this);
   for(int i=0;i<count;i++){
     rows[i]=lv_button_create(viewport);
     lv_obj_set_pos(rows[i],0,i*rowHeight+2);lv_obj_set_size(rows[i],width-12,rowHeight-4);
     lv_obj_set_style_radius(rows[i],style.radius,0);lv_obj_set_style_shadow_width(rows[i],0,0);
     lv_obj_add_event_cb(rows[i],event,LV_EVENT_CLICKED,this);
     auto* label=lv_label_create(rows[i]);
     lv_label_set_text_fmt(label,"%s  %s  >",items[i].icon?items[i].icon:"",items[i].label?items[i].label:"");
     lv_obj_set_style_text_color(label,lv_color_hex(style.text),0);lv_obj_align(label,LV_ALIGN_LEFT_MID,0,0);
   }
   lv_obj_update_layout(parent);lastSelected=lastFirst=-1;update();return true;
 }
 void end(){if(viewport)lv_obj_delete(viewport);viewport=nullptr;delete[] rows;rows=nullptr;}
 int selected()const{return nav.selected;}
 void onActivate(void(*cb)(int)){nav.onActivate=cb;}
 void select(int i){if(viewport){nav.select(i);update();}}
 void move(int d){if(viewport){nav.move(d);update();}}
 void activate(){if(viewport)nav.activate();}
 void update(){
   if(!viewport||(nav.selected==lastSelected&&nav.first==lastFirst))return;
   for(int i=0;i<count;i++)lv_obj_set_style_bg_color(rows[i],lv_color_hex(i==nav.selected?style.selected:style.row),0);
   if(nav.first!=lastFirst)lv_obj_scroll_to_y(viewport,nav.first*rowHeight,style.animate?LV_ANIM_ON:LV_ANIM_OFF);
   lastSelected=nav.selected;lastFirst=nav.first;
 }
};
}}
