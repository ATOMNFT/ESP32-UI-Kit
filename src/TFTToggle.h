#pragma once
#include <TFT_eSPI.h>
namespace ATOMNFT { namespace TFT {
struct ToggleStyle {
 uint16_t on=0x07E8,off=0x4208,knob=0xFFFF,background=0x0841,text=0xFFFF,duration=180;
};
class AnimatedToggle {
public:
 using Callback=void (*)(bool);
 AnimatedToggle(TFT_eSPI& display,int x,int y,int w,int h,const char* label,bool initial,ToggleStyle style=ToggleStyle())
 :d(display),x(x),y(y),w(w),h(h),label(label),s(style),state(initial),position(initial?1.0f:0.0f),start(position){}
 void begin(){dirty=true;draw();}
 bool value()const{return state;}
 void onChange(Callback cb){callback=cb;}
 void setValue(bool v,uint32_t now){if(v==state)return;advance(now);start=position;state=v;started=now;animating=true;dirty=true;if(callback)callback(state);}
 void input(bool down,int px,int py,uint32_t now){if(down&&!held)armed=inside(px,py);if(down&&!inside(px,py))armed=false;if(!down&&held&&armed)setValue(!state,now);held=down;}
 void update(uint32_t now){advance(now);if(dirty)draw();}
private:
 TFT_eSPI& d;int x,y,w,h;const char* label;ToggleStyle s;bool state,dirty=true,animating=false,held=false,armed=false;float position,start;uint32_t started;Callback callback=nullptr;
 bool inside(int px,int py)const{return px>=x&&px<x+w&&py>=y&&py<y+h;}
 void advance(uint32_t now){if(!animating)return;float t=s.duration?float(uint32_t(now-started))/s.duration:1.0f;if(t>=1){t=1;animating=false;}float eased=t*t*(3-2*t);float next=start+((state?1.0f:0.0f)-start)*eased;if(next!=position){position=next;dirty=true;}}
 void draw(){int trackW=2*h,tx=x+w-trackW,r=h/2,kr=r-4;d.setTextDatum(ML_DATUM);d.setTextColor(s.text,s.background);d.drawString(label,x+4,y+h/2,2);d.fillRoundRect(tx,y,trackW,h,r,state?s.on:s.off);int cx=tx+r+int(position*(trackW-2*r)+0.5f);d.fillCircle(cx,y+r,kr,s.knob);dirty=false;}
};
}}
