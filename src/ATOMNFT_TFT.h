#pragma once
#include <TFT_eSPI.h>
#include "GaugeModel.h"
#include "TFTToggle.h"
#include "MenuModel.h"
#include "TFTMenu.h"
#include "TFTToast.h"
namespace ATOMNFT { namespace TFT {
class RadialGauge {
 TFT_eSPI& d; TFT_eSprite sprite; int x=0,y=0,n=0; bool ready=false; int last=-1; float lastValue=NAN; uint32_t frame=0,lastColor=0; const char* unit="%";
 uint16_t rgb(uint32_t c){return d.color565(c>>16,(c>>8)&255,c&255);}
 public: GaugeModel model; GaugeStyle style;
 explicit RadialGauge(TFT_eSPI& display):d(display),sprite(&display){}
 bool begin(int cx,int cy,int radius,const char* u="%") {if(radius<30)return false; if(ready)sprite.deleteSprite();n=radius*2+4;x=cx-n/2;y=cy-n/2;unit=u;sprite.setColorDepth(16);ready=sprite.createSprite(n,n)!=nullptr;last=-1;return ready;}
 void setRange(float a,float b){model.setRange(a,b);last=-1;}
 void setValue(float v){model.setValue(v,millis(),style.duration);}
 void update(){if(!ready)return;uint32_t now=millis();if(now-frame<33)return;frame=now;model.advance(now);int p=model.percent();uint32_t c=model.color(style);float v=roundf(model.current*10)/10;if(p==last&&v==lastValue&&c==lastColor)return;last=p;lastValue=v;lastColor=c;
 sprite.fillSprite(rgb(style.bg));int r=n/2-9;for(int i=0;i<=270;i+=2){float a=(135+i)*DEG_TO_RAD;int px=n/2+lroundf(r*cosf(a)),py=n/2+lroundf(r*sinf(a));sprite.fillCircle(px,py,5,rgb(i<=p*2.7f&&p>0?c:style.track));}
 sprite.setTextDatum(MC_DATUM);sprite.setTextColor(rgb(style.text),rgb(style.bg));sprite.drawFloat(v,1,n/2,n/2-8,2);sprite.drawString(unit,n/2,n/2+14,2);sprite.pushSprite(x,y);}
};
}}
