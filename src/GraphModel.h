#pragma once
#include <stdint.h>
#include <cmath>

namespace ATOMNFT {

// Shared timing and scaling options; no display or Arduino dependency.
struct GraphConfig {
  uint32_t sampleMs = 250, frameMs = 33, scaleEaseMs = 450;
  bool smoothScroll = true;
  float minimum = 0, maximum = 100;
  bool autoScale = true;
};

class GraphModel {
public:
  static constexpr int Capacity = 120;       // Visible history
  static constexpr int Storage = Capacity+1; // Extra sample for edge interpolation

  int size() const { return count; }
  int visibleCount() const { return count > Capacity ? Capacity : count; }
  float latest() const { return count ? at(count-1) : 0.0f; }
  float low() const { return viewLow; }
  float high() const { return viewHigh; }
  float phase() const { return drawPhase; }

  void clear() {
    head = count = 0;
    scaleReady = animating = false;
    dirty = true;
  }
  void invalidate() { dirty = true; }
  bool push(float value, uint32_t now) {
    if (!std::isfinite(value) || fabsf(value) > 1e12f) return false;
    samples[head] = value;
    head = (head+1)%Storage;
    if (count < Storage) ++count;
    lastPush = now;
    dirty = true;
    return true;
  }

  // Returns true only when a new frame should be rendered.
  bool update(const GraphConfig& config, uint32_t now) {
    if ((!dirty && !animating) || uint32_t(now-lastFrame) < config.frameMs) return false;
    uint32_t dt = lastFrame ? uint32_t(now-lastFrame) : config.frameMs;
    lastFrame = now;
    dirty = false;
    drawPhase = phaseAt(config, now);
    animating = drawPhase < 1.0f;

    float lo = config.minimum, hi = config.maximum;
    if (!std::isfinite(lo) || !std::isfinite(hi) || hi <= lo ||
        fabsf(lo) > 1e12f || fabsf(hi) > 1e12f) {
      lo = 0; hi = 100;
    }
    if (config.autoScale && count) {
      lo = hi = at(0);
      for (int i=1; i<count; ++i) {
        lo = fminf(lo, at(i)); hi = fmaxf(hi, at(i));
      }
      float pad = fmaxf((hi-lo)*0.1f, fmaxf(1.0f, fabsf(hi)*0.00001f));
      lo -= pad; hi += pad;
    }
    easeScale(config, lo, hi, dt);
    return true;
  }

  // v1.0.4: one-sample-delayed viewport; clip crossing segments at plot edges.
  // Draw receives integer pixel coordinates for each visible line segment.
  template<class Draw>
  void traceSegments(int left, int right, int top, int bottom, Draw draw) const {
    if (right <= left || bottom <= top) return;
    const float step = float(right-left)/(Capacity-1);
    for (int i=1; i<count; ++i) {
      float x1 = right-(count-i)*step+(1-drawPhase)*step;
      float x2 = x1+step;
      if (x2 < left || x1 > right) continue;
      float y1 = bottom-fmaxf(0,fminf(1,(at(i-1)-viewLow)/(viewHigh-viewLow)))*(bottom-top);
      float y2 = bottom-fmaxf(0,fminf(1,(at(i)-viewLow)/(viewHigh-viewLow)))*(bottom-top);
      if (x1 < left) {
        y1 += (y2-y1)*(left-x1)/(x2-x1); x1 = left;
      }
      if (x2 > right) {
        y2 = y1+(y2-y1)*(right-x1)/(x2-x1); x2 = right;
      }
      draw(int(lroundf(x1)),int(lroundf(y1)),int(lroundf(x2)),int(lroundf(y2)));
    }
  }

private:
  float samples[Storage] = {};
  int head = 0, count = 0;
  bool dirty = true, scaleReady = false, animating = false;
  uint32_t lastFrame = 0, lastPush = 0;
  float viewLow = 0, viewHigh = 100, drawPhase = 1.0f;

  float at(int i) const { return samples[(head+Storage-count+i)%Storage]; }
  float phaseAt(const GraphConfig& config, uint32_t now) const {
    if (!config.smoothScroll || count<2 || !config.sampleMs) return 1.0f;
    return fminf(1.0f,float(uint32_t(now-lastPush))/config.sampleMs);
  }

  void easeScale(const GraphConfig& config, float lo, float hi, uint32_t dt) {
    if (!scaleReady || !config.autoScale || !config.scaleEaseMs) {
      viewLow = lo; viewHigh = hi; scaleReady = true; return;
    }
    // Expand immediately to avoid clipping; ease contraction to reduce jumps.
    float a = 1.0f-expf(-float(dt)/config.scaleEaseMs);
    float eps = fmaxf((hi-lo)*0.001f,0.00001f);
    viewLow = lo<viewLow ? lo : viewLow+(lo-viewLow)*a;
    viewHigh = hi>viewHigh ? hi : viewHigh+(hi-viewHigh)*a;
    if (fabsf(viewLow-lo)<=eps) viewLow=lo;
    if (fabsf(viewHigh-hi)<=eps) viewHigh=hi;
    animating |= (viewLow!=lo || viewHigh!=hi);
  }
};

} // namespace ATOMNFT
