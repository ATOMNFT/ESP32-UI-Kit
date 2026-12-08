#pragma once
#include <Arduino.h>
namespace ATOMNFT {
struct GaugeStyle {
  uint32_t bg=0x0b111b, track=0x243344, normal=0x22d3ee, warning=0xf59e0b, critical=0xef4444, text=0xffffff;
  uint16_t duration=350;
};
class GaugeModel {
 public:
  float low=0, high=100, warning=65, critical=85, current=0;
  void setRange(float a,float b){if(b<=a)return; low=a;high=b;current=target=start=a;warning=a+(b-a)*.65f;critical=a+(b-a)*.85f;}
  void setThresholds(float w,float c){if(w<=c){warning=w;critical=c;}}
  void setValue(float v,uint32_t now,uint16_t duration){if(!isfinite(v))return;v=constrain(v,low,high);if(v==target)return;advance(now);start=current;target=v;began=now;ms=duration;}
  void advance(uint32_t now){float t=ms?min(1.0f,float(uint32_t(now-began))/ms):1.0f;current=start+(target-start)*t*t*(3-2*t);}
  int percent() const{return lroundf(100*(current-low)/(high-low));}
  uint32_t color(const GaugeStyle& s) const{return current>=critical?s.critical:current>=warning?s.warning:s.normal;}
 private:
  float start=0,target=0;uint32_t began=0;uint16_t ms=0;
};
}
