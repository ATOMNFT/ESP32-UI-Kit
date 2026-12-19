#pragma once
#include <TFT_eSPI.h>
#include "GaugeModel.h"

namespace ATOMNFT { namespace TFT {

class RadialGauge {
 static constexpr int BandRows = 40;
 static constexpr int DotCount = 136;
 TFT_eSPI& d;
 TFT_eSprite sprite;
 int x=0,y=0,n=0;
 int16_t dotX[DotCount], dotY[DotCount];
 bool ready=false,buffered=false;
 int last=-1;
 float lastValue=NAN;
 uint32_t frame=0,lastColor=0,lastBg=0,lastTrack=0,lastText=0;
 const char* unit="%";

 uint16_t rgb(uint32_t c){return d.color565(c>>16,(c>>8)&255,c&255);}

 template<class Canvas>
 void drawRing(Canvas& canvas,int top,int rows,int p,uint16_t active,uint16_t track){
  for(int i=0;i<DotCount;++i){
   const int py=dotY[i]-top;
   if(py+5<0 || py-5>=rows)continue;
   canvas.fillCircle(dotX[i],py,5,(p>0 && i*2<=p*2.7f)?active:track);
  }
 }

 template<class Canvas>
 void drawText(Canvas& canvas,int top,float v,uint16_t text,uint16_t bg){
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextSize(1);
  canvas.setTextPadding(0);
  canvas.setTextColor(text,bg);
  canvas.drawFloat(v,1,n/2,n/2-8-top,2);
  canvas.drawString(unit,n/2,n/2+14-top,2);
 }

 void drawBand(int top,int rows,bool labels,int p,float v,uint16_t active,uint16_t track,uint16_t text,uint16_t bg){
  sprite.fillSprite(bg);
  drawRing(sprite,top,rows,p,active,track);
  if(labels)drawText(sprite,top,v,text,bg);
  // Crop the final partial band rather than writing outside the gauge.
  sprite.pushSprite(x,y+top,0,0,n,rows);
 }

 void redraw(int p,float v,uint32_t c){
  const uint16_t bg=rgb(style.bg),track=rgb(style.track),active=rgb(c),text=rgb(style.text);
  if(buffered){
   // Keep both font-2 labels in one band to avoid clipping across seams.
   const int middle=n/2-18;
   for(int top=0;top<middle;top+=BandRows)
    drawBand(top,(middle-top<BandRows?middle-top:BandRows),false,p,v,active,track,text,bg);
   drawBand(middle,BandRows,true,p,v,active,track,text,bg);
   for(int top=middle+BandRows;top<n;top+=BandRows)
    drawBand(top,(n-top<BandRows?n-top:BandRows),false,p,v,active,track,text,bg);
  }else{
   // Reserve the gauge rectangle and clip text/primitives to it.
   // Restore the full-screen viewport afterwards (see integration notes).
   d.setViewport(x,y,n,n);
   d.startWrite();
   d.fillRect(0,0,n,n,bg);
   drawRing(d,0,n,p,active,track);
   drawText(d,0,v,text,bg);
   d.endWrite();
   d.resetViewport();
  }
 }

public:
 GaugeModel model;
 GaugeStyle style;
 explicit RadialGauge(TFT_eSPI& display):d(display),sprite(&display){}
 RadialGauge(const RadialGauge&)=delete;
 RadialGauge& operator=(const RadialGauge&)=delete;
 ~RadialGauge(){end();}

 // Existing API: try the reduced RGB565 buffer, then fall back to direct drawing.
 bool begin(int cx,int cy,int radius,const char* u="%"){return begin(cx,cy,radius,u,true);}

 // Pass false to explicitly select zero-sprite mode (also useful for hardware tests).
 bool begin(int cx,int cy,int radius,const char* u,bool tryBuffer){
  const int w=d.width(),h=d.height();
  if(radius<30 || radius>(min(w,h)-4)/2)return false;
  const int size=radius*2+4,half=size/2;
  if(cx<half || cy<half || cx>w-half || cy>h-half)return false;
  end();
  n=size;x=cx-half;y=cy-half;unit=u?u:"";
  const int r=half-9;
  for(int i=0;i<DotCount;++i){
   const float a=(135+i*2)*DEG_TO_RAD;
   dotX[i]=half+lroundf(r*cosf(a));
   dotY[i]=half+lroundf(r*sinf(a));
  }
  if(tryBuffer){
   sprite.setColorDepth(16);
   buffered=sprite.createSprite(n,BandRows)!=nullptr;
  }
  ready=true;
  last=-1;
  frame=millis()-33U; // Ensure the initial frame can render immediately.
  return true;
 }

 void end(){
  if(buffered)sprite.deleteSprite();
  ready=buffered=false;
  last=-1;
 }
 bool isBuffered() const{return buffered;}
 // Nominal pixel storage, excluding the sprite library's small allocation overhead.
 uint32_t bufferBytes() const{return buffered?uint32_t(n)*BandRows*2U:0U;}

 void setRange(float a,float b){model.setRange(a,b);last=-1;}
 void setValue(float v){model.setValue(v,millis(),style.duration);}
 void update(){
  if(!ready)return;
  const uint32_t now=millis();
  if(now-frame<33)return;
  frame=now;
  model.advance(now);
  const int p=model.percent();
  const uint32_t c=model.color(style);
  const float v=roundf(model.current*10)/10;
  if(p==last&&v==lastValue&&c==lastColor&&style.bg==lastBg&&style.track==lastTrack&&style.text==lastText)return;
  last=p;lastValue=v;lastColor=c;lastBg=style.bg;lastTrack=style.track;lastText=style.text;
  redraw(p,v,c);
 }
};
}}
