# ATOMNFT ESP32 UI Kit

Early development snapshot **v0.1.0-dev**, not yet validated or released. Source includes reusable TFT toggle, TFT and LVGL radial gauges, a shared navigation model, and standalone TFT/LVGL animated menu examples. The LVGL toggle and extracting menu renderers into library classes remain planned.

## Frameworks
- **TFT_eSPI 2.5.x**: include `<ATOMNFT_TFT.h>`; TFT examples need TFT_eSPI and the board-specific display setup.
- **LVGL v9.2.x**: include `<ATOMNFT_LVGL.h>`; the LVGL widget header does not depend on TFT_eSPI, although the included CYD LVGL example uses TFT_eSPI as its display driver.
- ESP32 Arduino Core 3.x targeted; XPT2046_Touchscreen 1.4 for touchscreen menu/toggle examples.

## Installation
Download the `dev` branch as ZIP and install through Arduino IDE → Sketch → Include Library → Add .ZIP Library (or install source folder manually). Install the dependencies for the framework and examples you want to use. This snapshot is not confirmed compiled on Arduino CLI or tested on hardware.

## CYD board
ESP32-2432S028R landscape ILI9341 320×240: TFT MOSI13 MISO12 SCLK14 CS15 DC2 RST-1 BL21 HIGH, touch VSPI CLK25 MISO39 MOSI32 CS33. Calibrate touch coordinates for your rotation. For ST7789 boards, configure TFT_eSPI and dimensions for your board; adapt inputs separately.

## Available components
| ID | Component | TFT_eSPI | LVGL v9 |
|---|---|---|---|
| 001 | Animated Toggle | `TFTToggle.h` widget and example | Pending |
| 002 | Animated Navigation Menu | Standalone example + shared `MenuModel.h` | Standalone example + shared `MenuModel.h` |
| 003 | Animated Radial Gauge | `ATOMNFT_TFT.h` gauge and example | `ATOMNFT_LVGL.h` gauge and example |

## Gauge usage
See `examples/RadialGauge_TFT` or `examples/RadialGauge_LVGL`. Set `model.setThresholds(65,85)` and update widget regularly. LVGL must be initialized with display driver/tick before `begin()`. For LVGL, call `lv_timer_handler()` from your main loop. TFT radial gauge uses a full-sprite buffer of approximately 61 KB at radius 85; check free contiguous memory on your board.

## Testing needed before release
Compile both gauges and menu examples with pinned library versions; verify display rotation, touch input, redraw, animation smoothness, and thresholds on CYD; correct any compile failures. Do not treat this development snapshot as hardware-verified. Keep `main` unchanged until testing and review.

MIT licensed. © 2026 ATOMNFT.
