#pragma once
#include <TFT_eSPI.h>
#include <math.h>
#include "MenuItem.h"
#include "MenuModel.h"

namespace ATOMNFT { namespace TFT {

struct MenuStyle {
 uint16_t background=0x0841, row=0x2146, selected=0x04D5, text=0xffff;
 uint8_t radius=7, font=2;
 uint16_t duration=220; // Milliseconds; zero disables animation.
};

class NavigationMenu {
 TFT_eSPI& display; TFT_eSprite canvas;
 const MenuItem* items; int count,visible,x=0,y=0,w=0,h=0;
 MenuModel nav;
 bool ready=false,buffered=false,dirty=true,held=false,animating=false;
 int pressed=-1,pressX=0,pressY=0;
 float visualFirst=0,visualSelected=0,startFirst=0,startSelected=0;
 uint32_t began=0,lastFrame=0;
 uint16_t animationDuration=0;
 int drawnFirst=0,drawnOffset=0;

 void advance(uint32_t now){
  if(!animating)return;
  const uint32_t elapsed=now-began;
  if(elapsed>=animationDuration){
   visualFirst=nav.first;visualSelected=nav.selected;animating=false;return;
  }
  float t=float(elapsed)/animationDuration;
  t=t*t*(3.0f-2.0f*t);
  visualFirst=startFirst+(nav.first-startFirst)*t;
  visualSelected=startSelected+(nav.selected-startSelected)*t;
 }

 void retarget(int oldSelected,int oldFirst,uint32_t now){
  if(oldSelected==nav.selected&&oldFirst==nav.first)return;
  // External navigation invalidates an in-progress row press.
  pressed=-1;
  if(!style.duration || fabsf(nav.first-visualFirst)>=visible ||
     fabsf(nav.selected-visualSelected)>=visible){
   // Skip long jumps/wraps rather than animating through offscreen items.
   visualFirst=nav.first;visualSelected=nav.selected;animating=false;
  }else{
   startFirst=visualFirst;startSelected=visualSelected;
   began=now;animationDuration=style.duration;animating=true;
  }
  dirty=true;
 }

 static uint16_t blend565(uint16_t from,uint16_t to,float t){
  if(t<=0)return from;
  if(t>=1)return to;
  const int r=lroundf(((from>>11)&31)*(1-t)+((to>>11)&31)*t);
  const int g=lroundf(((from>>5)&63)*(1-t)+((to>>5)&63)*t);
  const int b=lroundf((from&31)*(1-t)+(to&31)*t);
  return uint16_t((r<<11)|(g<<5)|b);
 }

 int hitTest(int px,int py)const{
  if(px<x||px>=x+w||py<y||py>=y+h*visible)return -1;
  const int row=drawnFirst+(py-y+drawnOffset)/h;
  return row<count?row:-1;
 }

 template<class Surface>
 void paint(Surface& s){
  s.setTextDatum(ML_DATUM);
  s.setTextSize(1);
  s.setTextPadding(0);
  for(int i=0;i<=visible&&drawnFirst+i<count;++i){
   const int n=drawnFirst+i,py=i*h-drawnOffset+2;
   if(py>=h*visible||py+h-4<=0)continue;
   const float weight=1.0f-fabsf(n-visualSelected);
   const uint16_t bg=blend565(style.row,style.selected,weight);
   s.fillRoundRect(0,py,w-2,h-4,style.radius,bg);
   s.setTextColor(style.text,bg);
   s.drawString(items[n].icon?items[n].icon:"",12,py+h/2-2,style.font);
   s.drawString(items[n].label?items[n].label:"",44,py+h/2-2,style.font);
  }
 }

public:
 MenuStyle style;
 NavigationMenu(TFT_eSPI& d,const MenuItem* list,int n,int rows=4)
 :display(d),canvas(&d),items(list),count(n),visible(rows>0?rows:1),nav(n,visible){}
 NavigationMenu(const NavigationMenu&)=delete;
 NavigationMenu& operator=(const NavigationMenu&)=delete;
 ~NavigationMenu(){end();}

 bool begin(int left,int top,int width,int rowHeight){
  return begin(left,top,width,rowHeight,true);
 }
 // Explicit direct mode also exercises the allocation-failure rendering path.
 bool begin(int left,int top,int width,int rowHeight,bool tryBuffer){
  const int dw=display.width(),dh=display.height();
  if(!items||count<=0||width<80||rowHeight<20||left<0||top<0||
     width>dw||left>dw-width||rowHeight>dh/visible||top>dh-rowHeight*visible)return false;
  end();
  x=left;y=top;w=width;h=rowHeight;
  if(tryBuffer){
   canvas.setColorDepth(16);
   buffered=canvas.createSprite(w,h*visible)!=nullptr;
  }
  visualFirst=nav.first;visualSelected=nav.selected;
  ready=true;dirty=true;lastFrame=millis()-33U;update();
  return true;
 }

 void end(){
  if(buffered)canvas.deleteSprite();
  buffered=false;ready=false;held=false;pressed=-1;animating=false;
 }

 bool usesSprite()const{return buffered;}
 bool isAnimating()const{return animating;}
 int selected()const{return nav.selected;}
 void onActivate(void(*cb)(int)){nav.onActivate=cb;}

 void select(int i){
  if(!ready)return;
  const uint32_t now=millis();
  advance(now);
  const int previous=nav.selected,first=nav.first;
  nav.select(i);retarget(previous,first,now);
 }

 void move(int delta){
  if(!ready)return;
  const uint32_t now=millis();
  advance(now);
  const int previous=nav.selected,first=nav.first;
  nav.move(delta);retarget(previous,first,now);
 }

 void activate(){if(ready)nav.activate();}
 void invalidate(){dirty=true;}

 // Hit-test the last rendered frame, not the target viewport.
 // A tap selects; activate() remains a separate action.
 void input(bool down,int px,int py){
  if(!ready)return;
  const int hit=hitTest(px,py);
  if(down&&!held)pressed=hit;
  if(down){pressX=px;pressY=py;if(hit!=pressed)pressed=-1;}
  if(!down&&held&&pressed>=0&&hitTest(pressX,pressY)==pressed)select(pressed);
  held=down;if(!down)pressed=-1;
 }

 void update(){
  if(!ready||(!dirty&&!animating))return;
  const uint32_t now=millis();
  if(uint32_t(now-lastFrame)<33)return;
  lastFrame=now;advance(now);
  drawnFirst=int(floorf(visualFirst));
  drawnOffset=lroundf((visualFirst-drawnFirst)*h);
  if(drawnOffset>=h){++drawnFirst;drawnOffset=0;}
  if(buffered){
   canvas.fillSprite(style.background);paint(canvas);canvas.pushSprite(x,y);
  }else{
   // Clip partially visible scrolling rows to the menu rectangle.
   display.setViewport(x,y,w,h*visible);
   display.startWrite();
   display.fillRect(0,0,w,h*visible,style.background);
   paint(display);
   display.endWrite();display.resetViewport();
  }
  dirty=animating;
 }
};
}}
