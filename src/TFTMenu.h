#pragma once
#include <TFT_eSPI.h>
#include "MenuItem.h"
#include "MenuModel.h"
namespace ATOMNFT { namespace TFT {
struct MenuStyle {
 uint16_t background=0x0841, row=0x2146, selected=0x04D5, text=0xffff;
 uint8_t radius=7, font=2;
};
class NavigationMenu {
 TFT_eSPI& display; TFT_eSprite canvas;
 const MenuItem* items; int count,visible,x,y,w,h;
 MenuModel nav; bool ready=false, buffered=false,dirty=true,held=false;
 int pressed=-1;
 public:
 MenuStyle style;
 NavigationMenu(TFT_eSPI& d,const MenuItem* list,int n,int rows=4)
 :display(d),canvas(&d),items(list),count(n),visible(rows>0?rows:1),nav(n,visible){}
 NavigationMenu(const NavigationMenu&)=delete;
 NavigationMenu& operator=(const NavigationMenu&)=delete;
 ~NavigationMenu(){end();}
 bool begin(int left,int top,int width,int rowHeight){
   end();if(!items||count<=0||width<80||rowHeight<20)return false;
   x=left;y=top;w=width;h=rowHeight;
   canvas.setColorDepth(16);buffered=canvas.createSprite(w,h*visible)!=nullptr;
   ready=true;dirty=true;update();return true;
 }
 void end(){if(buffered)canvas.deleteSprite();buffered=false;ready=false;held=false;pressed=-1;}
 bool usesSprite()const{return buffered;}
 int selected()const{return nav.selected;}
 void onActivate(void(*cb)(int)){nav.onActivate=cb;}
 void select(int i){if(!ready)return;nav.select(i);dirty=true;}
 void move(int delta){if(!ready)return;nav.move(delta);dirty=true;}
 void activate(){if(ready)nav.activate();}
 void invalidate(){dirty=true;}
 // Touch input in display coordinates; tap selects, activate() confirms.
 void input(bool down,int px,int py){
   if(!ready)return;
   int hit=-1;
   if(px>=x&&px<x+w&&py>=y&&py<y+h*visible){
     int n=nav.first+(py-y)/h;if(n<count)hit=n;
   }
   if(down&&!held)pressed=hit;
   if(down&&hit!=pressed)pressed=-1;
   if(!down&&held&&pressed>=0)select(pressed);
   held=down;if(!down)pressed=-1;
 }
 void update(){
   if(!ready||!dirty)return;
   if(buffered){canvas.fillSprite(style.background);paint(canvas,0,0);canvas.pushSprite(x,y);}
   else {display.fillRect(x,y,w,h*visible,style.background);paint(display,x,y);}
   dirty=false;
 }
 private:
 template<class Surface> void paint(Surface& s,int ox,int oy){
   for(int i=0;i<visible&&nav.first+i<count;i++){
     int n=nav.first+i,py=oy+i*h+2;
     uint16_t bg=n==nav.selected?style.selected:style.row;
     s.fillRoundRect(ox,py,w-2,h-4,style.radius,bg);
     s.setTextColor(style.text,bg);s.setTextDatum(ML_DATUM);
     s.drawString(items[n].icon?items[n].icon:"",ox+12,py+h/2-2,style.font);
     s.drawString(items[n].label?items[n].label:"",ox+44,py+h/2-2,style.font);
   }
 }
};
}}
