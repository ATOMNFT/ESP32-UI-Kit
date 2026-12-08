#pragma once
namespace ATOMNFT {
class MenuModel {
 int count,visible;
 public:
 int selected=0,first=0;
 void (*onActivate)(int)=nullptr;
 MenuModel(int n,int v):count(n>0?n:1),visible(v>0?v:1){}
 void select(int i){selected=i<0?0:i>=count?count-1:i;if(selected<first)first=selected;if(selected>=first+visible)first=selected-visible+1;}
 void move(int d){select((selected+d%count+count)%count);}
 void activate(){if(onActivate)onActivate(selected);}
};
}
