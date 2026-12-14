#pragma once
#include <TFT_eSPI.h>
#include "ToastModel.h"
namespace ATOMNFT { namespace TFT {
struct ToastStyle { uint16_t background=0x10C3,surface=0x2107,text=0xFFFF; uint16_t colors[4]={0x07FF,0x2EEA,0xFD20,0xF986}; uint16_t animation=220; int16_t width=288,height=48,top=8; };
class ToastQueue {
 TFT_eSPI& d; ToastStyle s; ToastModel model; int last=-1; bool ready=false;
 int x() const{return (d.width()-s.width)/2;}
 void draw(int offset){
  d.fillRect(x(),s.top,s.width,s.height,s.background);
  if(offset>=s.width)return;
  d.setViewport(x(),s.top,s.width,s.height);
  auto &i=model.item(); auto color=s.colors[static_cast<unsigned>(i.kind)];
  d.fillRoundRect(offset,0,s.width,s.height,7,s.surface);
  d.fillRect(offset,5,4,s.height-10,color);
  d.setTextDatum(TL_DATUM);d.setTextColor(color,s.surface);d.drawString(ToastModel::title(i.kind),offset+12,6,2);
  d.setTextColor(s.text,s.surface);d.drawString(i.message,offset+12,25,1);d.drawString("x",offset+s.width-17,6,2);d.resetViewport();
 }
public:
 explicit ToastQueue(TFT_eSPI& display,ToastStyle style=ToastStyle()):d(display),s(style){}
 bool begin(){if(ready)end();ready=s.width>=100&&s.height>=40&&s.width<=d.width()&&s.top>=0&&int(s.top)+s.height<=d.height();last=-1;return ready;}
 void end(){if(ready)d.fillRect(x(),s.top,s.width,s.height,s.background);ready=false;model.clear();last=-1;}
 bool push(ToastKind k,const char* msg,uint32_t hold=2500){return ready&&model.push(k,msg,hold);}
 uint8_t pending() const{return model.pending();}
 void dismiss(uint32_t now){model.dismiss(now);}
 bool hit(int px,int py) const{return ready&&model.phase()==ToastModel::Hold&&px>=x()&&px<x()+s.width&&py>=s.top&&py<s.top+s.height;}
 void update(uint32_t now){if(!ready)return;bool fresh=model.advance(now,s.animation?s.animation:1);if(fresh)last=-1;if(model.phase()==ToastModel::Idle&&last<0)return;int offset=lroundf(s.width*model.hiddenFraction(now,s.animation));if(offset!=last){draw(offset);last=offset;}}
};
}}
