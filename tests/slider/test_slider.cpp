#include <cassert>
#include <climits>
#include <iostream>
#include "SliderModel.h"
using namespace ATOMNFT;
int main() {
  SliderValue v(0,100,5);
  assert(v.setValue(50) && v.getValue()==50);
  for(int i=45;i>=0;i-=5) {assert(v.adjust(-1)); assert(v.getValue()==i);}
  assert(!v.adjust(-1));
  for(int i=5;i<=100;i+=5) {assert(v.adjust(1)); assert(v.getValue()==i);}
  assert(!v.adjust(1) && !v.adjust(0));
  assert(v.setValue(46) && v.getValue()==45);
  assert(!v.setValue(44));
  assert(v.setValue(INT_MIN) && v.getValue()==0);
  assert(v.setValue(INT_MAX) && v.getValue()==100);
  SliderValue irregular(-3,9,5);
  assert(irregular.adjust(1) && irregular.getValue()==2);
  assert(irregular.adjust(1) && irregular.getValue()==7);
  assert(irregular.adjust(1) && irregular.getValue()==9);
  assert(irregular.adjust(-1) && irregular.getValue()==7);
  assert(irregular.adjust(-1) && irregular.getValue()==2);
  assert(irregular.adjust(-1) && irregular.getValue()==-3);
  SliderValue fixed(5,5,0); assert(!fixed.adjust(1));
  SliderButtons b;
  b.begin(false,false,0);
  assert(b.update(true,false,5)==0);
  assert(b.update(false,false,10)==0);
  assert(b.update(true,false,15)==0);
  assert(b.update(true,false,39)==0);
  assert(b.update(true,false,40)==-1);
  assert(b.update(true,false,439)==0);
  assert(b.update(true,false,440)==-1);
  assert(b.update(true,false,539)==0);
  assert(b.update(true,false,540)==-1);
  assert(b.update(false,false,640)==0);
  assert(b.update(false,false,665)==0);
  assert(b.update(false,true,700)==0);
  assert(b.update(false,true,725)==1);
  assert(b.update(true,true,730)==0);
  assert(b.update(false,true,800)==0);
  assert(b.update(false,true,1200)==0);
  assert(b.update(false,false,1300)==0);
  assert(b.update(false,false,1325)==0);
  assert(b.update(false,true,1400)==0);
  assert(b.update(false,true,1425)==1);
  SliderButtons boot; boot.begin(true,false,0);
  assert(boot.update(true,false,500)==0);
  assert(boot.update(false,false,600)==0);
  assert(boot.update(false,false,625)==0);
  assert(boot.update(true,false,650)==0);
  assert(boot.update(true,false,675)==-1);
  SliderButtons rollover; rollover.begin(false,false,UINT32_MAX-40);
  assert(rollover.update(false,true,UINT32_MAX-10)==0);
  assert(rollover.update(false,true,14)==1);
  assert(rollover.update(false,true,414)==1);
  std::cout<<"PASS: range, steps, endpoints, non-divisible range, debounce, repeat, release, chord, boot hold, millis wrap\n";
}
