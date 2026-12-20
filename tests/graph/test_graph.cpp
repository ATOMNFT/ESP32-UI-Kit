#include "GraphModel.h"
#include <cassert>
#include <cmath>
#include <cstdio>

using ATOMNFT::GraphConfig;
using ATOMNFT::GraphModel;

int main() {
  GraphConfig cfg;
  cfg.autoScale = false;
  GraphModel m;
  assert(m.update(cfg, 33));
  assert(!m.update(cfg, 66)); // no changes, no redraw
  assert(!m.push(NAN, 100) && !m.push(INFINITY, 100) && !m.push(1e13f, 100));
  assert(m.size() == 0);
  assert(m.push(0, 100));
  assert(m.update(cfg, 100));
  assert(m.push(100, 350));
  assert(m.update(cfg, 350));
  assert(m.phase() == 0.0f);
  assert(!m.update(cfg, 351)); // frame throttle
  assert(m.update(cfg, 475));
  assert(fabsf(m.phase()-0.5f) < 1e-6f);
  int segments = 0;
  m.traceSegments(0, 238, 0, 100, [&](int x1,int y1,int x2,int y2){
    ++segments;
    assert(x1==237 && x2==238 && y1==100 && y2==50);
  });
  assert(segments==1);
  assert(m.update(cfg, 600));
  assert(m.phase() == 1.0f);
  assert(!m.update(cfg, 633));

  // Wrap the fixed buffer; clipping must stay inside the plot.
  cfg.smoothScroll = false;
  for (int i=0;i<400;++i) assert(m.push(float(i%101), 1000+i*250));
  assert(m.size()==121 && m.visibleCount()==120 && m.latest()==float(399%101));
  assert(m.update(cfg, 101000));
  segments=0;
  m.traceSegments(10, 248, 20, 120,[&](int x1,int y1,int x2,int y2){
    ++segments;
    assert(x1>=10 && x2<=248 && x1<=x2);
    assert(y1>=20 && y1<=120 && y2>=20 && y2<=120);
  });
  assert(segments>0 && segments<=120);

  // Invalid fixed scale falls back to 0..100.
  cfg.minimum=100; cfg.maximum=1;
  m.invalidate();
  assert(m.update(cfg,101033));
  assert(m.low()==0 && m.high()==100);
  m.clear();
  assert(m.size()==0 && m.visibleCount()==0);
  cfg.autoScale=true;
  cfg.minimum=0; cfg.maximum=100;
  assert(m.push(50,102000) && m.update(cfg,102000));
  assert(m.low()==49 && m.high()==51);
  assert(m.push(100,102250) && m.update(cfg,102250));
  assert(m.low()==45 && m.high()==105); // immediate expansion

  // Expire the outlier, then observe eased contraction and eventual settling.
  for (int i=0;i<121;++i) {
    uint32_t now=102500+i*250;
    assert(m.push(50,now) && m.update(cfg,now));
  }
  assert(m.low()>45 && m.low()<49 && m.high()>51 && m.high()<105);
  for (uint32_t now=132533;now<142500;now+=33) m.update(cfg,now);
  assert(m.low()==49 && m.high()==51);
  assert(!m.update(cfg,143000));

  // Unsigned millis rollover must preserve the phase and frame throttle.
  GraphModel rollover;
  cfg.smoothScroll=true; cfg.autoScale=false;
  assert(rollover.push(1, UINT32_MAX-300));
  assert(rollover.update(cfg, UINT32_MAX-300));
  assert(rollover.push(2, UINT32_MAX-100));
  assert(rollover.update(cfg, UINT32_MAX-100));
  assert(rollover.update(cfg,24));
  assert(fabsf(rollover.phase()-0.5f)<1e-6f);
  assert(!rollover.update(cfg,25));

  std::puts("Graph model regression passed (timing, clipping, ring, range, easing, rollover)");
}
