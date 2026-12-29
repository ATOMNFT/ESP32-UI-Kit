#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "SliderModel.h"

namespace ATOMNFT { namespace TFT {

// ---- Configurable RGB565 styling ----
struct SliderStyle {
  uint16_t bg=0x1082, track=0x4208, fill=0x07FF, knob=0xFFFF;
  uint16_t text=0xFFFF, muted=0xAD75;
};

// ---- Reusable TFT slider widget ----
// Geometry assumes at least 100x78 px; the demo uses 224x86.
class Slider {
public:
  using ChangeCallback=void (*)(int);
private:
  TFT_eSPI &display_;
  TFT_eSprite strip_;
  SliderValue value_;
  bool captured_=false, previousDown_=false;
  int x_=0, y_=0, w_=0, h_=0, visual_=0, displayed_=0;
  const char *unit_="%";
  bool ready_=false, buffered_=false, dirty_=true, labelDirty_=true;
  uint32_t frame_=0;
  ChangeCallback callback_=nullptr;
  static constexpr int KNOB=8, STRIP_H=22, PAD=12;

  int pixel() const {
    int64_t span=int64_t(value_.maximum())-value_.minimum();
    return PAD+(span ? int((int64_t(value_.getValue())-value_.minimum())*(w_-2*PAD-1)/span) : 0);
  }
  template<class Canvas> void drawTrack(Canvas &c,int ox,int oy) {
    const int cy=oy+STRIP_H/2;
    c.fillRect(ox,oy,w_,STRIP_H,style.bg);
    c.fillRoundRect(ox+PAD,cy-4,w_-2*PAD,8,4,style.track);
    if (visual_>PAD) c.fillRect(ox+PAD,cy-3,visual_-PAD,6,style.fill);
    c.fillCircle(ox+visual_,cy,KNOB,style.knob);
  }
  void drawLabels() {
    char left[24], right[24];
    snprintf(left,sizeof(left),"%d%s",value_.minimum(),unit_);
    snprintf(right,sizeof(right),"%d%s",value_.maximum(),unit_);
    display_.setTextColor(style.muted,style.bg);
    display_.setTextFont(2); display_.setTextSize(1);
    display_.setTextDatum(BL_DATUM); display_.drawString(left,x_+PAD,y_+h_);
    display_.setTextDatum(BR_DATUM); display_.drawString(right,x_+w_-PAD,y_+h_);
    display_.setTextDatum(TL_DATUM);
  }
public:
  SliderStyle style;
  explicit Slider(TFT_eSPI &d):display_(d),strip_(&d) {}
  Slider(const Slider&)=delete;
  Slider& operator=(const Slider&)=delete;
  ~Slider(){end();}

  // ---- Initialize the rectangle and optional track sprite ----
  bool begin(int x,int y,int w,int h,int lo=0,int hi=100,int step=5,
             int initial=50,const char *unit="%") {
    end();
    if(x<0||y<0||w<100||h<78||w>display_.width()-x||h>display_.height()-y||hi<=lo||step<=0||!unit) return false;
    x_=x;y_=y;w_=w;h_=h;unit_=unit;value_=SliderValue(lo,hi,step);
    frame_=0;
    value_.setValue(initial); visual_=pixel(); displayed_=visual_;
    strip_.setColorDepth(16);
    buffered_=strip_.createSprite(w_,STRIP_H)!=nullptr;
    display_.fillRect(x_,y_,w_,h_,style.bg);
    drawLabels(); ready_=true; dirty_=labelDirty_=true;
    return true;
  }
  void end(){if(buffered_)strip_.deleteSprite();buffered_=ready_=captured_=previousDown_=false;}
  size_t bufferBytes() const {return buffered_ ? size_t(w_)*STRIP_H*2 : 0;}
  bool usesBuffer() const { return buffered_; }
  int getValue() const { return value_.getValue(); }
  void onChange(ChangeCallback cb) { callback_=cb; }
  void invalidate() { dirty_=labelDirty_=true; if (ready_) drawLabels(); }
  // ---- Optional calibrated pointer adapter (CYD) ----
  // Capture only a press starting inside the widget; drag beyond ends clamps.
  bool input(bool down,int px,int py) {
    if(!ready_) return false;
    if(down && !previousDown_) captured_=px>=x_&&px<x_+w_&&py>=y_&&py<y_+h_;
    if(!down) captured_=false;
    previousDown_=down;
    if(!captured_||!down) return false;
    int p=px-x_;
    if(p<PAD) p=PAD;
    if(p>w_-PAD-1) p=w_-PAD-1;
    int span=w_-2*PAD-1;
    int64_t range=int64_t(value_.maximum())-value_.minimum();
    return setValue(int(int64_t(value_.minimum())+((int64_t(p-PAD)*range+span/2)/span)));
  }
  bool setValue(int v) {
    if (!value_.setValue(v)) return false;
    dirty_=labelDirty_=true;
    if (callback_) callback_(getValue());
    return true;
  }
  bool adjust(int direction) {
    if (!value_.adjust(direction)) return false;
    dirty_=labelDirty_=true;
    if (callback_) callback_(getValue());
    return true;
  }
  // ---- Refresh only changed label and track; no blocking animation ----
  void update(uint32_t now=millis()) {
    if (!ready_ || uint32_t(now-frame_)<16) return;
    frame_=now;
    if (labelDirty_) {
      char text[24]; snprintf(text,sizeof(text),"%d%s",getValue(),unit_);
      display_.fillRect(x_,y_,w_,33,style.bg);
      display_.setTextColor(style.text,style.bg);
      display_.setTextDatum(TC_DATUM); display_.setTextFont(2);
      display_.setTextSize(2); display_.drawString(text,x_+w_/2,y_);
      display_.setTextSize(1); display_.setTextDatum(TL_DATUM);
      labelDirty_=false;
    }
    const int target=pixel(), delta=target-visual_;
    if (delta) {
      int movement=delta/3;
      visual_+= movement ? movement : (delta>0 ? 1 : -1);
    }
    if (!dirty_ && visual_==displayed_) return;
    if (buffered_) {
      drawTrack(strip_,0,0);
      strip_.pushSprite(x_,y_+38+(h_-86>0 ? (h_-86)/2 : 0));
    } else drawTrack(display_,x_,y_+38+(h_-86>0 ? (h_-86)/2 : 0));
    displayed_=visual_; dirty_=false;
  }
};

}} // namespace ATOMNFT::TFT
