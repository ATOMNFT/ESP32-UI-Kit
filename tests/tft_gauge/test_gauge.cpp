#include <cassert>
#include <iostream>
#include "TFTGauge.h"

uint32_t fakeMillis=0;
bool TFT_eSprite::failAllocation=false;
int TFT_eSprite::attempts=0,TFT_eSprite::live=0,TFT_eSprite::requestedWidth=0,TFT_eSprite::requestedHeight=0;

using ATOMNFT::TFT::RadialGauge;

int main(){
 TFT_eSPI display,reference;
 RadialGauge gauge(display),direct(reference);
 assert(!gauge.begin(160,120,29));
 assert(!gauge.begin(0,0,85));
 assert(TFT_eSprite::attempts==0);
 assert(gauge.begin(160,120,85));
 assert(gauge.isBuffered());
 assert(gauge.bufferBytes()==13920);
 assert(TFT_eSprite::requestedWidth==174&&TFT_eSprite::requestedHeight==40);
 assert(TFT_eSprite::live==1);
 assert(direct.begin(160,120,85,"%",false));
 assert(!direct.isBuffered()&&direct.bufferBytes()==0&&TFT_eSprite::attempts==1);
 for(int val: {0,17,65,85,100,32,0}){
  gauge.setValue(val);direct.setValue(val);
  fakeMillis+=400;
  gauge.update();direct.update();
  assert(display.raster()==reference.raster());
  assert(display.raster().front()==0x1234&&display.raster().back()==0x1234);
 }
 // Simulate the actual createSprite failure, not just forced-direct selection.
 TFT_eSprite::failAllocation=true;
 assert(gauge.begin(160,120,85));
 assert(!gauge.isBuffered()&&gauge.bufferBytes()==0&&TFT_eSprite::live==0);
 gauge.setValue(85);direct.setValue(85);fakeMillis+=400;
 gauge.update();direct.update();
 assert(display.raster()==reference.raster());
 assert(display.width()==320&&display.height()==240);
 int fills=display.fills;
 fakeMillis+=40;gauge.update();assert(display.fills==fills);
 gauge.style.bg=0x334455;direct.style.bg=0x334455;
 fakeMillis+=40;gauge.update();direct.update();assert(display.raster()==reference.raster());
 // Recovery, repeated begin/end, smaller radius and partial bands.
 TFT_eSprite::failAllocation=false;
 assert(gauge.begin(160,120,30));assert(gauge.isBuffered());
 assert(gauge.bufferBytes()==5120);
 assert(direct.begin(160,120,30,"%",false));
 fakeMillis+=40;gauge.update();direct.update();assert(display.raster()==reference.raster());
 gauge.end();gauge.end();assert(TFT_eSprite::live==0);
 fills=display.fills;fakeMillis+=40;gauge.update();assert(display.fills==fills);
 assert(gauge.begin(160,120,85));
 assert(gauge.isBuffered());gauge.end();assert(TFT_eSprite::live==0);
 std::cout<<"TFT gauge: band coverage, automatic allocation failure, direct mode, recovery, lifecycle and redraw tests passed\n";
}
