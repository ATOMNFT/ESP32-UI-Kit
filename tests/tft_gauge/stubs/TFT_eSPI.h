#pragma once
#include "Arduino.h"
#include <vector>
constexpr int MC_DATUM=4, ML_DATUM=3;

// A clipped in-memory raster. Text is deliberately represented by rectangles:
// this tests band boundaries and placement, not TFT_eSPI font rasterization.
class TFT_eSPI {
protected:
 int w,h,vx=0,vy=0,vw,vh;
 std::vector<uint16_t> pixels;
 uint16_t fg=0,bg=0;
 void pixel(int x,int y,uint16_t c){
  if(x>=0&&y>=0&&x<vw&&y<vh)pixels[(y+vy)*w+x+vx]=c;
 }
public:
 int fills=0,maxFillArea=0,blitPixels=0;
 explicit TFT_eSPI(int width=320,int height=240):w(width),h(height),vw(width),vh(height),pixels(w*h,0x1234){}
 int width()const{return vw;}
 int height()const{return vh;}
 uint16_t color565(uint8_t r,uint8_t g,uint8_t b){return ((r&248)<<8)|((g&252)<<3)|(b>>3);}
 void setViewport(int x,int y,int width,int height){vx=x;vy=y;vw=width;vh=height;}
 void resetViewport(){setViewport(0,0,w,h);}
 void startWrite(){}
 void endWrite(){}
 void fillRect(int x,int y,int width,int height,uint16_t c){
  ++fills;maxFillArea=std::max(maxFillArea,width*height);
  for(int j=y;j<y+height;++j)for(int i=x;i<x+width;++i)pixel(i,j,c);
 }
 void fillCircle(int x,int y,int r,uint16_t c){
  for(int j=-r;j<=r;++j)for(int i=-r;i<=r;++i)if(i*i+j*j<=r*r)pixel(x+i,y+j,c);
 }
 void fillRoundRect(int x,int y,int width,int height,int,uint16_t c){fillRect(x,y,width,height,c);}
 void setTextDatum(int){}
 void setTextSize(int){}
 void setTextPadding(int){}
 void setTextColor(uint16_t f,uint16_t b){fg=f;bg=b;}
 void drawFloat(float,int,int x,int y,int){fillRect(x-19,y-8,38,16,fg);}
 void drawString(const char*,int x,int y,int){fillRect(x-8,y-8,16,16,fg);}
 const std::vector<uint16_t>& raster()const{return pixels;}
 void blit(int x,int y,int width,int height,const std::vector<uint16_t>& source,int stride,int sx=0,int sy=0){
  blitPixels+=width*height;
  for(int j=0;j<height;++j)for(int i=0;i<width;++i)pixel(x+i,y+j,source[(j+sy)*stride+i+sx]);
 }
};

class TFT_eSprite : public TFT_eSPI {
 TFT_eSPI* target;
 bool allocated=false;
public:
 static bool failAllocation;
 static int attempts,live,requestedWidth,requestedHeight;
 explicit TFT_eSprite(TFT_eSPI* t):TFT_eSPI(0,0),target(t){}
 void setColorDepth(int){}
 void* createSprite(int width,int height){
  ++attempts;requestedWidth=width;requestedHeight=height;
  if(failAllocation)return nullptr;
  w=width;h=height;resetViewport();pixels.assign(w*h,0);
  allocated=true;++live;return pixels.data();
 }
 void deleteSprite(){if(allocated){allocated=false;--live;pixels.clear();}}
 void fillSprite(uint16_t c){fillRect(0,0,w,h,c);}
 void pushSprite(int x,int y){target->blit(x,y,w,h,pixels,w);}
 void pushSprite(int x,int y,int sx,int sy,int width,int height){target->blit(x,y,width,height,pixels,w,sx,sy);}
};
