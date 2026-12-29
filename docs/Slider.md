# #006 — Slider Controls

**Flex_ESP32_UI_Kit — Created by ATOMNFT**


Library version: v0.5.0. Four standalone sketches passed maintainer hardware testing on December 28, 2026: CYD TFT v1.0.1, CYD LVGL v1.0.0, original T-Display TFT v1.0.0 and original T-Display LVGL v1.0.0. The CYD TFT Serial output showed 5-point steps and both endpoints; the CYD LVGL checklist was reported 10/10. Both TTGO sketches were reported working great. Exact local toolchain revisions and individual TTGO observations were not separately logged. **All four integrated library examples also passed maintainer hardware testing on December 28, 2026; the TFT versions were reported much smoother.** All 26 Arduino compilations and both supporting jobs passed [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52385900714) at implementation commit `5eae754`. All 28 jobs also passed after the Flex rebranding merge ([post-merge CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52431020797), commit `3704134`).

## Examples

| Example | Hardware / input | Nominal pixel buffer |
|---|---|---:|
| `Slider_TFT` | CYD, calibrated XPT2046 touch | 12,320 bytes (280 × 22 × 2) |
| `Slider_LVGL` | CYD, native LVGL pointer | 12,800 bytes (320 × 20 × 2) |
| `Slider_TDisplay_TFT` | Original T-Display, GPIO0/35 | 9,856 bytes (224 × 22 × 2) |
| `Slider_TDisplay_LVGL` | Original T-Display, GPIO0/35 | 9,600 bytes (240 × 20 × 2) |

TFT buffer allocation failure falls back to directly drawing the track, which may flicker. LVGL also needs its own object and rendering memory. No full framebuffer, PSRAM or filesystem is necessary. All defaults are demo state, not actual backlight controls.

## Install and hardware setup

Install the development library ZIP and TFT_eSPI 2.5.x. LVGL examples require LVGL v9 with slider and label widgets enabled (standalone baseline targets 9.0.0; CI pins 9.2.2). CYD examples require XPT2046_Touchscreen 1.4. CI uses ESP32 Arduino 3.0.7; standalone targets included 2.0.17. Select your proven board configuration.

- CYD: 320 × 240 in landscape rotation 1, ILI9341; TFT MOSI 13, MISO 12, SCK 14, CS 15, DC 2, backlight 21. Touch uses separate VSPI: SCK 25, MISO 39, MOSI 32, CS 33. Keep the tested raw calibration and adjust if the axes differ.
- Original T-Display: ST7789, 240 × 135 landscape, TFT_eSPI Setup25 or equivalent. See [the T-Display guide](TTGO-T-Display.md). GPIO0 decrease uses INPUT_PULLUP, GPIO35 increase uses INPUT with the board pull-up. Release GPIO0 during reset/upload. No touchscreen library required.
- Serial Monitor: 115200 baud, initial Level: 50.

## Library APIs

The header-only backends share `ATOMNFT::SliderValue` and `ATOMNFT::SliderButtons` from `SliderModel.h`. Each widget has configurable public `style`, `getValue()`, `setValue(v)`, `adjust(direction)`, `onChange(void (*)(int))`, `begin(...)` and `end()`. Callback fires only when the quantized value changes, not on initial construction. Default range 0–100, step 5, initial 50. Specify a persistent unit string, e.g. "%".

### TFT_eSPI
```cpp
#include <Flex_ESP32_UI_Kit_TFT.h>
TFT_eSPI tft;
ATOMNFT::TFT::Slider slider(tft);
// After TFT initialization:
bool ready = slider.begin(20, 85, 280, 96, 0, 100, 5, 50, "%");
// In the UI loop, call on every touch poll including release:
// slider.input(pressed, x, y);
// slider.update();
```
The pointer adapter captures a press that starts anywhere inside the reserved widget rectangle; dragging past the left/right edges clamps to the endpoints. The integrated CYD TFT uses the smaller redraw/track-sprite renderer from the tested TTGO source; it is not a byte-for-byte copy of the original CYD drawing code. Set style before begin and check the returned geometry result. `usesBuffer()` / `bufferBytes()` report the renderer's allocation mode. `end()` releases the sprite; it does not erase the old area. Reserve at least 100 × 78 pixels.

### LVGL
```cpp
#include <Flex_ESP32_UI_Kit_LVGL.h>
ATOMNFT::LVGL::Slider slider;
// After LVGL initialization with display + pointer input:
bool ready = slider.begin(lv_screen_active(), 15, 64, 290, 137,
                          0, 100, 5, 50, "%", true);
// slider.setValue(75); // native animated programmatic change
// In loop: lv_timer_handler();
```
Set the last parameter to false for button-only rendering. A native LVGL slider event snaps the value to the configured step. Pointer dragging is immediate, while programmatic changes animate. Use enabled Montserrat 24/20 if available, otherwise LV_FONT_DEFAULT. All calls must run on the LVGL/UI thread. Keep the C++ instance alive while its LVGL objects exist and call `end()` before destroying the instance. Parent deletion clears stored pointers. Use valid dimensions within the parent and ordinary displayable integer ranges/units; unusually long labels may clip.

### Buttons
```cpp
ATOMNFT::SliderButtons buttons(25, 400, 100);
// In setup: buttons.begin(digitalRead(0)==LOW, digitalRead(35)==LOW, millis());
// In loop:
int direction = buttons.update(digitalRead(0)==LOW, digitalRead(35)==LOW, millis());
if (direction) slider.adjust(direction);
```
First debounced press adjusts one step; hold for 400 ms to repeat every 100 ms. Both pressed together suppress subsequent adjustments until both are released; a previously accepted individual press may still count. No repeated value events at endpoints. GPIO35 does not have an internal pull-up.

## Integrated hardware checklist

Test all four examples after installing the development library:
1. Compile and upload with the appropriate board setup. Verify dimensions/colors and 50% at boot.
2. CYD: tap and drag the track to 0 and 100; serial values change in five-point steps; release, reverse direction and touch outside the slider.
3. TFT CYD: start a drag inside the widget, move past either endpoint, release outside and confirm clamping/capture behavior.
4. TTGO: short tap both buttons separately, hold each to the endpoint, release during repeat and press both together. Verify no wrap or duplicate endpoint callbacks.
5. Check track alignment, labels, responsiveness and flicker. TFT: verify reported pixel buffer; LVGL: verify display remains stable with/default font.
6. Run for at least one minute; reboot and confirm 50%. Record board/core/library versions and any anomalies.

## Automated tests

`g++ -std=c++11 -Wall -Wextra -Werror -I src tests/slider/test_slider.cpp -o /tmp/slider-test && /tmp/slider-test` covers the shared model and button state machine, not device rendering. The Arduino workflow discovers the four new examples automatically, raising the compilation matrix from 22 to 26. CI and integrated hardware results are recorded above. Timing and flicker improvements are qualitative, not benchmarked.
