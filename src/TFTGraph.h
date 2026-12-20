#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "GraphModel.h"

namespace ATOMNFT { namespace TFT {

struct GraphStyle : GraphConfig {
  uint16_t background=0x0862, grid=0x2945, trace=0x07FF, text=0xFFFF;
};

// ---- Reusable fixed-memory graph ----
class ScrollingGraph {
  TFT_eSPI &display;
  TFT_eSprite sprite;
  GraphModel model;
  int x=0,y=0,w=0,h=0;
  bool ready=false;
  int py(float v) const {
    float f=(v-model.low())/(model.high()-model.low()); if(f<0)f=0; if(f>1)f=1;
    return h-15-int(f*(h-36)+0.5f);
  }
public:
  GraphStyle style;
  explicit ScrollingGraph(TFT_eSPI &d):display(d),sprite(&d){}
  ScrollingGraph(const ScrollingGraph&)=delete;
  ScrollingGraph& operator=(const ScrollingGraph&)=delete;
  bool begin(int left,int top,int width,int height) {
    end();
    Serial.printf("Display: %d x %d; graph: %d x %d\n", display.width(),display.height(),width,height);
    if(left<0||top<0||width<100||height<60||width>display.width()-left||height>display.height()-top){Serial.println("Invalid graph geometry");return false;}
    x=left;y=top;w=width;h=height;
    Serial.printf("Free heap: %u; largest block: %u\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
    // RGB332: half the memory of RGB565.
    sprite.setColorDepth(8);
    ready=sprite.createSprite(w,h)!=nullptr;
    if(ready) Serial.println("Graph sprite: 8-bit");
    else Serial.println("8-bit graph sprite allocation failed");
    model.invalidate();return ready;
  }
  ~ScrollingGraph(){end();}
  void end(){if(ready)sprite.deleteSprite();ready=false;}
  void clear(){model.clear();}
  void push(float value){model.push(value,millis());}
  void invalidate(){model.invalidate();}
  void update(uint32_t now=millis()){
    if(!ready||!model.update(style,now))return;
    const float low=model.low(), high=model.high();
    const int count=model.size();
    sprite.fillSprite(style.background);sprite.setTextDatum(TL_DATUM);sprite.setTextColor(style.text,style.background);
    char label[48];if(count)snprintf(label,sizeof(label),"LIVE  %.1f",double(model.latest()));else snprintf(label,sizeof(label),"WAITING FOR DATA");sprite.drawString(label,4,3,1);
    const int left=42,right=w-5,top=21,bottom=h-15;
    for(int i=0;i<=4;++i){int gy=top+(bottom-top)*i/4;sprite.drawFastHLine(left,gy,right-left+1,style.grid);}
    for(int i=0;i<=5;++i){int gx=left+(right-left)*i/5;sprite.drawFastVLine(gx,top,bottom-top+1,style.grid);}
    snprintf(label,sizeof(label),"%.1f",double(high));sprite.drawString(label,1,top,1);snprintf(label,sizeof(label),"%.1f",double(low));sprite.drawString(label,1,bottom-7,1);
    if(count==1)sprite.drawPixel(right,py(model.latest()),style.trace);
    model.traceSegments(left,right,top,bottom,[&](int a,int b,int c,int d){sprite.drawLine(a,b,c,d,style.trace);});
    snprintf(label,sizeof(label),"%d samples",model.visibleCount());sprite.drawString(label,left,h-10,1);sprite.pushSprite(x,y);
  }
};

}} // namespace ATOMNFT::TFT
