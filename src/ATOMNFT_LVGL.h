#pragma once
#include <lvgl.h>
#include "GaugeModel.h"
#include "MenuModel.h"
#include "LVGLToggle.h"
#include "LVGLMenu.h"
#include "LVGLToast.h"
#include "LVGLGraph.h"
#include "LVGLSlider.h"
#if LVGL_VERSION_MAJOR != 9
#error LVGL v9 required
#endif
namespace ATOMNFT { namespace LVGL {
class RadialGauge {
 lv_obj_t *arc=nullptr,*label=nullptr;const char* unit="%";int last=-1;float lastValue=NAN;uint32_t lastColor=0;
 public: GaugeModel model;GaugeStyle style;
 void begin(lv_obj_t* parent,int diameter=180,const char* u="%") {unit=u;arc=lv_arc_create(parent);lv_obj_set_size(arc,diameter,diameter);lv_obj_center(arc);lv_arc_set_rotation(arc,135);lv_arc_set_bg_angles(arc,0,270);lv_arc_set_range(arc,0,100);lv_obj_remove_style(arc,nullptr,LV_PART_KNOB);lv_obj_remove_flag(arc,LV_OBJ_FLAG_CLICKABLE);lv_obj_set_style_arc_width(arc,10,LV_PART_MAIN);lv_obj_set_style_arc_width(arc,10,LV_PART_INDICATOR);lv_obj_set_style_arc_color(arc,lv_color_hex(style.track),LV_PART_MAIN);label=lv_label_create(arc);lv_obj_set_style_text_color(label,lv_color_hex(style.text),0);lv_obj_center(label);last=-1;update();}
 void setRange(float a,float b){model.setRange(a,b);last=-1;}
 void setValue(float v){model.setValue(v,millis(),style.duration);}
 void update(){if(!arc)return;model.advance(millis());int p=model.percent();float v=roundf(model.current*10)/10;uint32_t c=model.color(style);if(p==last&&v==lastValue&&c==lastColor)return;last=p;lastValue=v;lastColor=c;lv_arc_set_value(arc,p);lv_obj_set_style_arc_color(arc,lv_color_hex(c),LV_PART_INDICATOR);char b[48];snprintf(b,sizeof(b),"%.1f %s",double(v),unit);lv_label_set_text(label,b);lv_obj_center(label);}
 void end(){if(arc)lv_obj_delete(arc);arc=nullptr;label=nullptr;}
};
}}
