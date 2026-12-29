# #005 — Real-time Scrolling Graph

**Flex_ESP32_UI_Kit — Created by ATOMNFT**


Two reusable, nonblocking renderers share the fixed-memory `GraphModel.h` extracted from the maintainer-tested standalone v1.0.4 sketches. Both interpolate horizontal movement between samples, clip line segments at the plot edges, and optionally ease autoscale contraction. Expansion is immediate so new values are not clipped. This is a single-series telemetry widget, not a data logger.

## Examples and hardware

| Example | Target | Display |
|---|---|---|
| `ScrollingGraph_TFT` | ESP32-2432S028R (CYD) | 320 × 240 ILI9341 |
| `ScrollingGraph_LVGL` | CYD | 320 × 240 ILI9341 |
| `ScrollingGraph_TDisplay_TFT` | Original TTGO T-Display | 240 × 135 ST7789 |
| `ScrollingGraph_TDisplay_LVGL` | Original TTGO T-Display | 240 × 135 ST7789 |

All use Arduino ESP32, TFT_eSPI 2.5.x and (LVGL examples only) LVGL v9 with `LV_USE_LABEL` enabled and RGB565 display format. The standalone sketches were tested by the maintainer; the LVGL CYD setup reported LVGL 9.0.0. CI targets ESP32 core 3.0.7, TFT_eSPI 2.5.43 and LVGL 9.2.2. Select the correct board and TFT_eSPI User_Setup before compiling; the sketch's USE_TTGO flag selects only the backlight.

| Signal | CYD | Original T-Display |
|---|---:|---:|
| MOSI | 13 | 19 |
| MISO | 12 | Not used |
| SCLK | 14 | 18 |
| CS | 15 | 5 |
| DC | 2 | 16 |
| RST | -1 | 23 |
| BL (HIGH = on) | 21 | 4 |

The T-Display uses TFT_eSPI Setup25 (ST7789, native 135 × 240); see the [board guide](TTGO-T-Display.md). All four examples use rotation 1. No touch, buttons, Wi-Fi, SPIFFS or external sensor is required. The sample source is a synthetic sine wave with random variation, not measurement data.

## Integrating into firmware

TFT_eSPI:

```cpp
#include <Flex_ESP32_UI_Kit_TFT.h>
TFT_eSPI tft;
ATOMNFT::TFT::ScrollingGraph graph(tft);

void setup() {
  tft.init();
  tft.setRotation(1);
  // Configure backlight for your hardware before drawing.
  if (!graph.begin(4, 24, tft.width()-8, tft.height()-28)) {
    Serial.println("Graph init failed");
  }
}

void addReading(float value) { graph.push(value); }
void loop() { graph.update(); /* sample on your own schedule */ }
```

LVGL (display, buffer, and tick must already be configured):

```cpp
#include <Flex_ESP32_UI_Kit_LVGL.h>
ATOMNFT::LVGL::ScrollingGraph graph;

bool createGraph() {
  return graph.begin(lv_screen_active(), 4, 24, 312, 212);
}
void addReading(float value) { graph.push(value); }
void loopUI() {
  graph.update();
  lv_timer_handler();
}
```

Keep the display and graph alive for the duration of the UI. Check `begin()` before feeding/rendering. In a real application, call `push()` at your chosen sample interval (250 ms by default) and call `update()` frequently from the UI loop. The widget does not poll hardware or schedule acquisition. In LVGL use the UI thread for all widget calls.

### Public API

| Method | Behavior |
|---|---|
| TFT `begin(x,y,w,h)` | Allocates an 8-bit sprite; returns false for invalid geometry or insufficient contiguous heap. |
| LVGL `begin(parent,x,y,w,h)` | Creates panel, labels and custom plot; returns false for null parent, undersized geometry or a reported object allocation failure. |
| `push(float value)` | Store a new reading and mark dirty; ignores nonfinite values or magnitudes above 1e12. |
| `update(uint32_t now = millis())` | Advance phase and scale, redraw only when needed and at the configured frame interval. |
| `invalidate()` | Request repaint after style changes. |
| `clear()` | Empty history and reset autoscale on the next rendered frame. |
| `end()` | Free the sprite / delete the LVGL panel. History is retained until `clear()`. |

Call LVGL `end()` before the graph instance goes out of scope or LVGL shuts down; do not independently delete the internal objects. The parent-deletion callback clears widget pointers when the parent removes the panel. Call `end()` before replacing the parent as a rule. TFT requires at least 100 × 60 pixels within the physical display, LVGL at least 150 × 90 within the available parent area.

### Appearance and timing

```cpp
graph.style.sampleMs = 250;    // Match actual acquisition cadence
graph.style.frameMs = 33;      // Target ~30 frames/second
graph.style.scaleEaseMs = 450; // Contraction time constant; 0 = instant
graph.style.smoothScroll = true;
graph.style.autoScale = false;
graph.style.minimum = 0;
graph.style.maximum = 100;

// TFT only: graph.style.trace = TFT_GREEN;
// LVGL only: graph.style.trace = 0x22C55E;
graph.invalidate();
```

Colors (background, grid, trace, text) are RGB565 for TFT (quantized by the 8-bit sprite), RGB888 hex for LVGL. Use autoScale=true for automatic padded bounds. Set sampleMs=0 or smoothScroll=false to disable horizontal interpolation; actual frame rate depends on rendering workload. The scale falls back to 0..100 for invalid fixed limits.

## Memory and limitations

- Fixed 120 visible samples plus one interpolation sample: 484 bytes of float history, plus constant model state. At 250 ms per sample this is approximately 30 seconds of history. A label shows the newest reading immediately; the interpolated trace is up to one sampling interval behind.
- TFT: RGB332 sprite uses nominal 66,144 pixel bytes (312 × 212 CYD) or 24,824 (232 × 107 T-Display), plus allocation overhead. No direct-draw fallback: if `begin()` fails, reduce graph size or free memory and retry. 8-bit color reduces precision. Actual frame times depend on SPI and other firmware tasks.
- LVGL: both examples retain the tested 6,400-byte aligned RGB565 partial display buffer, plus LVGL objects, draw tasks and its configured memory pool. No graph-sized sprite. The example draws via a native LVGL object event; no LVGL chart widget required. A memory allocation assertion in LVGL may halt before a false return, depending on lv_conf.h.
- Regular sample cadence is required for the smoothest movement. Delayed/bursty samples are not timestamp-resampled; irregular timing may produce jumps. History, capacity and one-series support are fixed. Large numeric labels may clip; use suitable measurement units and bounds. LVGL only draws the trace once two valid samples are present.

## Test checklist (four integrated examples)

1. Install the dev branch ZIP into the intended Arduino sketchbook; remove/replace old duplicate UI Kit installs.
2. Select the correct board and TFT_eSPI setup. Open one of the four examples. Compile, then upload.
3. Open Serial Monitor at 115200. Check 320 × 240 or 240 × 135, as appropriate. TFT should report `Graph sprite: 8-bit`; LVGL should log successful init, display and buffer steps and `Graph init: OK`.
4. Check title, live value, high/low labels, grid, sample count and trace. Watch the graph fill and then scroll for at least five minutes (more than one history wrap).
5. Confirm interpolation is smooth between sample pushes, no blank frame, unexpected flicker, clipping or reset; compare with the standalone v1.0.4 behavior.
6. Change the trace color and set `autoScale=false` with a 0–100 range; rebuild and confirm the new color/range. Try `smoothScroll=false` to compare stepped scrolling.
7. Restore defaults, then test the other three target/backend combinations. Record board/core/framework versions and any visual or memory problems. Re-test existing examples before release.

## Maintainer-reported validation — 2026-12-20

Both standalone v1.0.4 and the four integrated library examples passed hardware testing:

| Example | Standalone v1.0.4 | Integrated hardware | Arduino CI |
|---|---|---|---|
| `ScrollingGraph_TFT` | Passed | Passed | Passed |
| `ScrollingGraph_LVGL` | Passed | Passed | Passed |
| `ScrollingGraph_TDisplay_TFT` | Passed | Passed | Passed |
| `ScrollingGraph_TDisplay_LVGL` | Passed | Passed | Passed |

All 22 example compilations passed [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50678158373) on implementation commit `029b9cf`, including all four graph examples. The graph model host regression passed locally. The maintainer confirmed the four integrated hardware tests passed as a group; individual checklist observations, run durations and exact hardware/toolchain revisions were not separately logged. This is not a blanket validation of other boards, LVGL configurations, or all numeric ranges.

## Host regression

The display-independent tests cover invalid samples and ranges, ring wrapping, frame throttling, interpolation and clipping, scale expansion/contraction, clear and millis rollover. From the repository root:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -I src tests/graph/test_graph.cpp -o /tmp/graph-test
/tmp/graph-test
```
