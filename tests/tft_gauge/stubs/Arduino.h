#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
using std::min;
using std::isfinite;
extern uint32_t fakeMillis;
inline uint32_t millis(){return fakeMillis;}
template<class T> T constrain(T v,T lo,T hi){return v<lo?lo:(v>hi?hi:v);}
constexpr float DEG_TO_RAD=0.017453292519943295f;
