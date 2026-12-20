#pragma once
#include <Arduino.h>
#include <lvgl.h>
#include "GraphModel.h"
#if LVGL_VERSION_MAJOR != 9
#error LVGL v9 required
#endif

namespace ATOMNFT { namespace LVGL {

struct GraphStyle : GraphConfig {
  uint32_t background=0x101C28, grid=0x293B4D, trace=0x22D3EE, text=0xFFFFFF;
};

// ---- Reusable chart with fixed-size circular history ----
class ScrollingGraph {
  GraphModel model;
  lv_obj_t *panel=nullptr,*chart=nullptr,*current=nullptr,*highLabel=nullptr,*lowLabel=nullptr,*footer=nullptr;

  static void drawPlot(lv_event_t* e){
    auto* self=static_cast<ScrollingGraph*>(lv_event_get_user_data(e));
    lv_area_t area;lv_obj_get_coords(self->chart,&area);
    auto* layer=lv_event_get_layer(e);
    lv_draw_line_dsc_t line;lv_draw_line_dsc_init(&line);
    auto draw=[&](int x1,int y1,int x2,int y2){line.p1.x=x1;line.p1.y=y1;line.p2.x=x2;line.p2.y=y2;lv_draw_line(layer,&line);};
    line.color=lv_color_hex(self->style.grid);line.width=1;
    for(int i=0;i<=4;++i){int y=area.y1+(area.y2-area.y1)*i/4;draw(area.x1,y,area.x2,y);}
    for(int i=0;i<=5;++i){int x=area.x1+(area.x2-area.x1)*i/5;draw(x,area.y1,x,area.y2);}
    line.color=lv_color_hex(self->style.trace);line.width=2;
    self->model.traceSegments(area.x1,area.x2,area.y1,area.y2,draw);
  }
  static void deleted(lv_event_t* e){
    auto* self=static_cast<ScrollingGraph*>(lv_event_get_user_data(e));
    self->panel=self->chart=self->current=self->highLabel=self->lowLabel=self->footer=nullptr;
  }
  lv_obj_t* label(int x,int y,int width){
    auto* l=lv_label_create(panel);if(!l)return nullptr;lv_obj_set_pos(l,x,y);lv_obj_set_width(l,width);lv_label_set_long_mode(l,LV_LABEL_LONG_CLIP);return l;
  }
public:
  GraphStyle style;
  ScrollingGraph()=default;
  ScrollingGraph(const ScrollingGraph&)=delete;
  ScrollingGraph& operator=(const ScrollingGraph&)=delete;
  // Call end before destroying this instance or shutting down LVGL.
  bool begin(lv_obj_t* parent,int x,int y,int w,int h){
    end();if(!parent||w<150||h<90)return false;
    Serial.println("Graph: creating panel");panel=lv_obj_create(parent);if(!panel)return false;lv_obj_set_pos(panel,x,y);lv_obj_set_size(panel,w,h);
    lv_obj_set_style_pad_all(panel,0,0);lv_obj_set_style_border_width(panel,0,0);lv_obj_set_style_radius(panel,5,0);lv_obj_remove_flag(panel,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(panel,deleted,LV_EVENT_DELETE,this);
    Serial.println("Graph: creating labels");current=label(5,2,w-10);highLabel=label(2,23,48);lowLabel=label(2,h-36,48);footer=label(5,h-18,w-10);
    if(!current||!highLabel||!lowLabel||!footer){end();return false;}
    Serial.println("Graph: creating chart");chart=lv_obj_create(panel);if(!chart){end();return false;}lv_obj_set_pos(chart,52,22);lv_obj_set_size(chart,w-58,h-43);
    lv_obj_set_style_pad_all(chart,0,0);lv_obj_set_style_border_width(chart,0,0);lv_obj_set_style_radius(chart,0,0);lv_obj_remove_flag(chart,LV_OBJ_FLAG_SCROLLABLE);
    Serial.println("Graph: configuring custom plot");lv_obj_add_event_cb(chart,drawPlot,LV_EVENT_DRAW_MAIN_END,this);
    model.invalidate();return true;
  }
  void end(){if(panel)lv_obj_delete(panel);}
  void clear(){model.clear();}
  void invalidate(){model.invalidate();}
  void push(float value){model.push(value,millis());}
  void update(uint32_t now=millis()){
    if(!panel||!model.update(style,now))return;
    const float lo=model.low(), hi=model.high();
    const int count=model.size();
    lv_obj_set_style_bg_color(panel,lv_color_hex(style.background),0);lv_obj_set_style_bg_color(chart,lv_color_hex(style.background),0);
    lv_obj_t* labels[]={current,highLabel,lowLabel,footer};for(auto* l:labels)lv_obj_set_style_text_color(l,lv_color_hex(style.text),0);
    char buf[48];if(count)snprintf(buf,sizeof(buf),"LIVE  %.1f",double(model.latest()));else snprintf(buf,sizeof(buf),"WAITING FOR DATA");lv_label_set_text(current,buf);
    snprintf(buf,sizeof(buf),"%.1f",double(hi));lv_label_set_text(highLabel,buf);snprintf(buf,sizeof(buf),"%.1f",double(lo));lv_label_set_text(lowLabel,buf);
    snprintf(buf,sizeof(buf),"%d samples",model.visibleCount());lv_label_set_text(footer,buf);lv_obj_invalidate(chart);
  }
};

}} // namespace ATOMNFT::LVGL
