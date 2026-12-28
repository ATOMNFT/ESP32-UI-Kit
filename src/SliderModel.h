#pragma once
#include <stdint.h>

namespace ATOMNFT {

// ---- Reusable stepped value model ----
// Endpoints are always reachable, even if the range is not divisible by step.
class SliderValue {
  int lo_, hi_, step_, value_;
public:
  SliderValue(int lo=0, int hi=100, int step=5)
    : lo_(lo), hi_(hi > lo ? hi : lo), step_(step > 0 ? step : 1), value_(lo) {}
  int minimum() const { return lo_; }
  int maximum() const { return hi_; }
  int getValue() const { return value_; }
  bool setValue(int requested) {
    int next;
    if (requested <= lo_) next=lo_;
    else if (requested >= hi_) next=hi_;
    else {
      int64_t q = int64_t(lo_) + ((int64_t(requested)-lo_+step_/2)/step_)*step_;
      next = q >= hi_ ? hi_ : int(q);
    }
    if (next == value_) return false;
    value_=next; return true;
  }
  bool adjust(int direction) {
    if (!direction || lo_ == hi_) return false;
    int64_t offset=int64_t(value_)-lo_, next=value_;
    if (direction > 0) next=int64_t(lo_)+(offset/step_+1)*step_;
    else if (offset > 0) next=int64_t(lo_)+((offset-1)/step_)*step_;
    if (next > hi_) next=hi_;
    if (next < lo_) next=lo_;
    return setValue(int(next));
  }
};

// ---- Nonblocking, active-low button controller (pass pressed=true) ----
// No Arduino dependencies: testable on a desktop and reusable in either UI.
class SliderButtons {
  struct Button {
    bool raw=false, stable=false;
    uint32_t changed=0;
    void begin(bool pressed,uint32_t now) { raw=stable=pressed; changed=now; }
    void update(bool pressed,uint32_t now,uint32_t debounce) {
      if (pressed != raw) { raw=pressed; changed=now; }
      if (uint32_t(now-changed) >= debounce) stable=raw;
    }
  } dec_, inc_;
  uint32_t debounce_, hold_, repeat_, last_;
  int active_=0;
  bool repeating_=false, blocked_=false;
public:
  SliderButtons(uint32_t debounce=25,uint32_t hold=400,uint32_t repeat=100)
    : debounce_(debounce), hold_(hold), repeat_(repeat), last_(0) {}
  void begin(bool dec,bool inc,uint32_t now) {
    dec_.begin(dec,now); inc_.begin(inc,now);
    active_=0; repeating_=false; blocked_=dec||inc; last_=now;
  }
  // Returns -1, 0 or +1. Both buttons cancel until both are released.
  int update(bool dec,bool inc,uint32_t now) {
    dec_.update(dec,now,debounce_); inc_.update(inc,now,debounce_);
    if ((dec && inc) || (dec_.stable && inc_.stable)) blocked_=true;
    if (blocked_) {
      active_=0; repeating_=false;
      if (!dec && !inc && !dec_.stable && !inc_.stable) blocked_=false;
      return 0;
    }
    int direction=dec_.stable ? -1 : inc_.stable ? 1 : 0;
    if (!direction) { active_=0; repeating_=false; return 0; }
    // Do not emit a repeat while the active button is physically released.
    if ((direction < 0 && !dec) || (direction > 0 && !inc)) return 0;
    if (direction != active_) {
      active_=direction; last_=now; repeating_=false; return direction;
    }
    if (uint32_t(now-last_) >= (repeating_ ? repeat_ : hold_)) {
      last_=now; repeating_=true; return direction;
    }
    return 0;
  }
};

} // namespace ATOMNFT
