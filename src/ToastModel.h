#pragma once
#include <Arduino.h>
#include <stdio.h>
#include <math.h>
namespace ATOMNFT {
enum class ToastKind : uint8_t { Info, Success, Warning, Error };
class ToastModel {
public:
 struct Item { char message[40]; ToastKind kind; uint32_t hold; };
 enum Phase { Idle, Enter, Hold, Exit };
private:
 Item q[6], active{}; uint8_t head=0,count=0; Phase state=Idle; uint32_t start=0;
public:
 bool push(ToastKind k,const char* msg,uint32_t hold=2500) {
  if(!msg||count==6||static_cast<unsigned>(k)>3)return false;
  Item &i=q[(head+count)%6]; snprintf(i.message,sizeof(i.message),"%s",msg); i.kind=k;i.hold=hold;++count;return true;
 }
 void clear(){head=count=0;state=Idle;}
 Phase phase() const{return state;}
 const Item& item() const{return active;}
 uint8_t pending() const{return count;}
 static const char* title(ToastKind k){static const char* names[]={"INFO","SUCCESS","WARNING","ERROR"};return names[static_cast<unsigned>(k)];}
 void dismiss(uint32_t now){if(state==Hold){state=Exit;start=now;}}
 // Returns true when a new item starts. Unsigned elapsed handles millis rollover.
 bool advance(uint32_t now,uint32_t duration){
  if(state==Idle){if(!count)return false;active=q[head];head=(head+1)%6;--count;state=Enter;start=now;return true;}
  uint32_t elapsed=now-start;
  if(state==Enter&&elapsed>=duration){state=Hold;start=now;}
  else if(state==Hold&&elapsed>=active.hold){state=Exit;start=now;}
  else if(state==Exit&&elapsed>=duration){state=Idle;}
  return false;
 }
 float hiddenFraction(uint32_t now,uint32_t duration) const{
  if(state==Idle)return 1; if(state==Hold)return 0;
  float p=fminf(1.0f,float(now-start)/(duration?duration:1));float e=p*p*(3-2*p);
  return state==Enter?1-e:e;
 }
};
}
