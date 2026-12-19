#include <cassert>
#include <iostream>
#include "TFTMenu.h"

uint32_t fakeMillis=0;
bool TFT_eSprite::failAllocation=false;
int TFT_eSprite::attempts=0,TFT_eSprite::live=0,TFT_eSprite::requestedWidth=0,TFT_eSprite::requestedHeight=0;
using ATOMNFT::TFT::NavigationMenu;
const ATOMNFT::MenuItem items[]={{"D","Dashboard"},{"W","WiFi"},{"B","Bluetooth"},{"S","System"},{"T","Telemetry"},{"F","Storage"},{"*","Settings"}};
int activated=-1;
void onActivate(int n){activated=n;}
uint16_t pixel(const TFT_eSPI& d,int x,int y){return d.raster()[y*320+x];}
void outsideUnchanged(const TFT_eSPI& d){
 for(int y=0;y<240;++y)for(int x=0;x<320;++x)
  if(x<8||x>=312||y<34||y>=202)assert(pixel(d,x,y)==0x1234);
}
int main(){
 TFT_eSPI a,b;
 NavigationMenu buffered(a,items,7,4),direct(b,items,7,4);
 assert(!buffered.begin(8,34,304,100));
 assert(!buffered.begin(-1,34,304,42));
 assert(buffered.begin(8,34,304,42));
 assert(buffered.usesSprite()&&TFT_eSprite::live==1);
 assert(TFT_eSprite::requestedWidth==304&&TFT_eSprite::requestedHeight==42);
 assert(buffered.bufferBytes()==25536);
 assert(direct.begin(8,34,304,42,false)&&!direct.usesSprite()&&direct.bufferBytes()==0);
 assert(a.raster()==b.raster());
 assert(pixel(a,290,54)==buffered.style.selected);
 buffered.onActivate(onActivate);
 auto tick=[&](uint32_t ms){fakeMillis+=ms;buffered.update();direct.update();assert(a.raster()==b.raster());outsideUnchanged(a);outsideUnchanged(b);};
 auto move=[&](int step){buffered.move(step);direct.move(step);};
 auto select=[&](int n){buffered.select(n);direct.select(n);};
 move(1);assert(buffered.selected()==1&&buffered.isAnimating());
 buffered.activate();assert(activated==1); // Logical selection/callback is immediate.
 int transferred=a.blitPixels;b.maxFillArea=0;
 tick(110);
 assert(a.blitPixels-transferred==2*304*42); // Repaint only the two changed rows.
 assert(b.maxFillArea<=304*42); // No whole-menu clear for selection-only changes.
 assert(pixel(a,290,54)!=buffered.style.row&&pixel(a,290,54)!=buffered.style.selected);
 assert(pixel(a,290,96)!=buffered.style.row&&pixel(a,290,96)!=buffered.style.selected);
 tick(110);assert(!buffered.isAnimating()&&pixel(a,290,96)==buffered.style.selected);
 // Scroll one row and test hit-testing in visually moving rows.
 select(3);tick(220);
 select(4);tick(110);
 assert(buffered.isAnimating()&&buffered.selected()==4);
 for(auto* m:{&buffered,&direct}){m->input(true,20,38);m->input(false,-1,-1);assert(m->selected()==0);}
 tick(220);assert(!buffered.isAnimating());
 // Touch that starts on a row and ends after another row has scrolled beneath it is cancelled.
 select(3);tick(220);select(4);
 for(auto* m:{&buffered,&direct})m->input(true,20,68);
 tick(110);
 for(auto* m:{&buffered,&direct}){m->input(false,-1,-1);assert(m->selected()==4);}
 tick(110);
 // Rapid retargeting, scrolling, wrap, no animation and renderer parity.
 move(1);tick(66);move(-1);tick(66);move(1);tick(220);
 assert(buffered.selected()==5&&!buffered.isAnimating());
 move(1);tick(220);move(1);tick(33);
 assert(buffered.selected()==0&&!buffered.isAnimating());
 buffered.style.duration=direct.style.duration=0;
 move(1);tick(33);assert(!buffered.isAnimating()&&pixel(a,290,96)==buffered.style.selected);
 // Idle redraw suppression, external input protection, and invalid geometry retaining the current instance.
 int fills=b.fills;tick(500);assert(b.fills==fills);
 assert(!buffered.begin(8,80,304,42)&&buffered.usesSprite());
 // Inject a real createSprite() failure. Preserve selected item and fall back.
 TFT_eSprite::failAllocation=true;
 assert(buffered.begin(8,34,304,42)&&!buffered.usesSprite()&&buffered.bufferBytes()==0&&TFT_eSprite::live==0);
 assert(a.raster()==b.raster());
 buffered.style.duration=direct.style.duration=220;
 move(1);tick(110);tick(110);
 TFT_eSprite::failAllocation=false;
 assert(buffered.begin(8,34,304,42)&&buffered.usesSprite()&&buffered.bufferBytes()==25536);
 // Styling/invalidation repaints the whole viewport, including blank rows.
 buffered.style.background=direct.style.background=0xAAAA;
 buffered.invalidate();direct.invalidate();tick(33);
 assert(pixel(a,311,34)==0xAAAA);
 {TFT_eSPI smallA,smallB;NavigationMenu shortA(smallA,items,2,4),shortB(smallB,items,2,4);
 assert(shortA.begin(8,34,304,42)&&shortB.begin(8,34,304,42,false));
 assert(smallA.raster()==smallB.raster());assert(pixel(smallA,200,170)==shortA.style.background);}
 // Unsigned timestamp wraps safely.
 fakeMillis=UINT32_MAX-60;move(1);tick(100);tick(120);assert(!buffered.isAnimating());
 buffered.end();buffered.end();assert(TFT_eSprite::live==0);
 std::cout<<"TFT menu: row buffer, dirty rows, animation, scrolling, clipping, input, wrap, fallback and recovery tests passed\n";
}
