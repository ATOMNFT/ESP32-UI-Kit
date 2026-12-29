<p align="center"><img src="assets/banner.svg" alt="Flex ESP32 UI Kit — Created by ATOMNFT — TFT_eSPI and LVGL v9" width="100%"></p>

<p align="center">
  <img src="https://img.shields.io/badge/status-CYD%20%2B%20T--Display%20tested-22C55E" alt="CYD and original T-Display tested">
  <img src="https://img.shields.io/badge/version-v0.5.0-0891B2" alt="Version v0.5.0">
  <img src="https://img.shields.io/badge/ESP32-Arduino-006F86" alt="ESP32 Arduino">
  <img src="https://img.shields.io/badge/TFT__eSPI-2.5.x-1185A5" alt="TFT eSPI 2.5">
  <img src="https://img.shields.io/badge/LVGL-v9.2.x-1185A5" alt="LVGL 9">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-22C55E" alt="MIT license"></a>
</p>

<p align="center"><strong>Flex_ESP32_UI_Kit — Created by ATOMNFT</strong><br><strong>Build interfaces, not boilerplate.</strong><br>Reusable display widgets and example sketches for ESP32 projects using <strong>TFT_eSPI</strong> and <strong>LVGL v9</strong>.</p>

> [!NOTE]
> **v0.5.0 — Slider Controls & Flex branding:** Adds reusable TFT_eSPI and LVGL sliders with CYD touch and original T-Display buttons. All four standalone and all four integrated slider examples passed maintainer hardware testing on December 28, 2026; the maintainer reports much smoother TFT versions. All 26 Arduino example compilations and both supporting jobs passed [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52385900714) on slider implementation commit `5eae754`. All 28 jobs also passed after the rebranding merge on `main` ([post-merge CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52431020797)). See [Releases](https://github.com/ATOMNFT/ESP32-UI-Kit/releases) for published versions. Gallery images are illustrative mockups, not hardware screenshots.

## Component gallery

<table>
  <tr><td align="center" width="33%"><a href="assets/preview-toggle.svg"><img src="assets/preview-toggle.svg" alt="Animated toggle switch mockup" width="100%"></a></td><td align="center" width="33%"><a href="assets/preview-menu.svg"><img src="assets/preview-menu.svg" alt="Animated menu mockup" width="100%"></a></td><td align="center" width="33%"><a href="assets/preview-gauge.svg"><img src="assets/preview-gauge.svg" alt="Animated radial gauge mockup" width="100%"></a></td></tr>
  <tr><td align="center"><b>#001 · Animated Toggle</b><br><sub>Touch controls and state callbacks</sub></td><td align="center"><b>#002 · Navigation Menu</b><br><sub>Selection, scrolling and input adapters</sub></td><td align="center"><b>#003 · Radial Gauge</b><br><sub>Animated values and thresholds</sub></td></tr>
</table>

<table>
  <tr><td align="center" width="33%"><a href="assets/preview-toast.svg"><img src="assets/preview-toast.svg" width="100%" alt="Toast notification style mockup"></a></td><td align="center" width="33%"><a href="assets/preview-graph.svg"><img src="assets/preview-graph.svg" width="100%" alt="Scrolling graph mockup"></a></td><td align="center" width="33%"><a href="assets/preview-slider.svg"><img src="assets/preview-slider.svg" width="100%" alt="Slider Controls mockup"></a></td></tr>
  <tr><td align="center"><b>#004 · Toast Notifications</b><br><sub>Illustrative styles; one toast visible at a time</sub></td><td align="center"><b>#005 · Scrolling Graph</b><br><sub>Real-time telemetry, smooth motion and adaptive scale</sub></td><td align="center"><b>#006 · Slider Controls</b><br><sub>Stepped touch and button adjustment</sub></td></tr>
</table>

## What's included?

| # | Component | TFT_eSPI | LVGL v9 | Current maturity |
|---|---|---|---|---|
| 001 | Animated Toggle | Library class + example | Library class + new example | CYD + original T-Display tested |
| 002 | Navigation Menu | Library class + examples | Library class + examples | CYD + original T-Display tested |
| 003 | Animated Radial Gauge | Library class + example | Library class + example | CYD + original T-Display tested; TFT flicker documented |
| 004 | Toast Notification System | Library class + example | Library class + example | CYD + original T-Display tested |
| 005 | Scrolling Graph | Library class + 2 examples | Library class + 2 examples | CYD + original T-Display hardware-tested (4/4 integrated graph examples) |
| 006 | Slider Controls | Library class + 2 examples | Library class + 2 examples | 4/4 standalone and 4/4 integrated hardware tests passed |

The goal is to offer **modular interfaces, nonblocking animation, configurable styling, and event/callback-driven behavior**. Each rendering backend has its own Flex-named entry point: `Flex_ESP32_UI_Kit_TFT.h` or `Flex_ESP32_UI_Kit_LVGL.h`.

## Hardware support

The initial examples focus on the **ESP32-2432S028R / CYD** (ILI9341, 320 × 240 landscape, XPT2046 touch). Ten dedicated examples for the original 240 × 135 TTGO T-Display (ST7789) across all five components have maintainer-reported hardware testing. The two new CYD graph examples passed as well; the ten existing CYD examples retain their earlier validation. Minor TFT gauge flicker remains; see the [T-Display setup and validation guide](docs/TTGO-T-Display.md) for details and limitations. All four additional integrated slider examples passed maintainer hardware testing on CYD and original T-Display; the maintainer reports smoother TFT rendering. ESP32-C3 Super Mini, LilyGO T-Embed and other T-Display variants remain unvalidated.

<details>
<summary><strong>CYD reference pin configuration</strong></summary>

| Display / touch signal | ESP32 GPIO |
|---|---:|
| TFT MOSI / MISO / SCLK | 13 / 12 / 14 |
| TFT CS / DC / RST | 15 / 2 / -1 |
| Backlight (HIGH = on) | 21 |
| Touch SCK / MISO / MOSI / CS | 25 / 39 / 32 / 33 |

Configure `TFT_eSPI/User_Setup.h` (or a selected custom setup) for your actual board. Touch calibration may need changing with rotation or hardware revision.

</details>

## Install

### 1. Get the library

1. Open the [GitHub releases page](https://github.com/ATOMNFT/ESP32-UI-Kit/releases).
2. Download the **Source code (zip)** from the [latest published release](https://github.com/ATOMNFT/ESP32-UI-Kit/releases/latest). For the newest merged code before a release, use the [main branch ZIP](https://github.com/ATOMNFT/ESP32-UI-Kit/archive/refs/heads/main.zip); use the [dev branch ZIP](https://github.com/ATOMNFT/ESP32-UI-Kit/archive/refs/heads/dev.zip) for development testing.
3. In Arduino IDE, choose **Sketch → Include Library → Add .ZIP Library** and select the downloaded ZIP.
4. Install only the framework libraries required by the sketch you intend to build.

**Note:** The kit is **not published in Arduino Library Manager**. Install the ZIP manually. Board-specific configuration is required.

### Upgrading from ATOMNFT ESP32 UI Kit

The library is now named `Flex_ESP32_UI_Kit`. Before installing it, move the old library folder outside your Arduino sketchbook's `libraries` directory (back it up first) so duplicate headers are not selected. The installed folder may be renamed to `Flex_ESP32_UI_Kit` if the ZIP installer keeps the old repository-derived name. The GitHub repository URL and legacy `ATOMNFT_TFT.h` / `ATOMNFT_LVGL.h` headers remain unchanged for compatibility. Existing `ATOMNFT::TFT` and `ATOMNFT::LVGL` namespaces are preserved; new sketches should prefer the Flex headers.

### 2. Install dependencies

| Requirement | Version | Needed for |
|---|---|---|
| ESP32 Arduino board package | 3.x (targeted) | All examples |
| TFT_eSPI | 2.5.x | TFT examples; also CYD-backed LVGL examples |
| LVGL | 9.2.x | LVGL examples |
| XPT2046_Touchscreen | 1.4 | CYD touch-enabled examples |
| SPI | Included with Arduino core | Touch-enabled examples |

**Independent backends:** Library consumers using `Flex_ESP32_UI_Kit_LVGL.h` do not require TFT_eSPI as a widget dependency. However, the **CYD LVGL example** uses TFT_eSPI to drive its physical display; a different LVGL display driver can be substituted in your own firmware.

### 3. Open an example

Under **File → Examples → Flex_ESP32_UI_Kit**, choose an available sketch (or open it under [`examples/`](https://github.com/ATOMNFT/ESP32-UI-Kit/tree/main/examples)). Select **ESP32 Dev Module** for CYD, review its `TFT_eSPI` setup and compile. Upload only once the configuration matches your board.

## Quick start

### TFT_eSPI: radial gauge

```cpp
#include <TFT_eSPI.h>
#include <Flex_ESP32_UI_Kit_TFT.h>

TFT_eSPI tft;
ATOMNFT::TFT::RadialGauge gauge(tft);

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  gauge.begin(160, 120, 85, "%");
  gauge.setRange(0, 100);
  gauge.model.setThresholds(65, 85);
  gauge.setValue(72);
}

void loop() {
  gauge.update();  // Nonblocking redraw
}
```

### LVGL v9: radial gauge

The LVGL display, buffer and tick **must already be initialized** before creating the widget:

```cpp
#include <lvgl.h>
#include <Flex_ESP32_UI_Kit_LVGL.h>

ATOMNFT::LVGL::RadialGauge gauge;

void createUI() {
  gauge.begin(lv_screen_active(), 180, "%");
  gauge.setRange(0, 100);
  gauge.model.setThresholds(65, 85);
  gauge.setValue(72);
}

void loopUI() {
  gauge.update();
  lv_timer_handler();
}
```

For full board setup, see the [TFT gauge example](https://github.com/ATOMNFT/ESP32-UI-Kit/blob/main/examples/RadialGauge_TFT/RadialGauge_TFT.ino) and [LVGL gauge example](https://github.com/ATOMNFT/ESP32-UI-Kit/blob/main/examples/RadialGauge_LVGL/RadialGauge_LVGL.ino).

## Reusable widget examples

- `AnimatedToggle_LVGL`: native LVGL switch with state callback.
- `NavigationMenu_TFT`: reusable menu with `select`, `move`, `activate`, `input` and `update`; nonblocking selection and scroll animations, with sprite allocation fallback.
- `NavigationMenu_LVGL`: reusable menu with native touch and animated scrolling; `move` and `activate` support external controls.

Keep menu item arrays, label strings and widget instances alive for the lifetime of the UI. For LVGL widgets call `end()` before deleting or replacing their parent; do not call widget methods after the parent is deleted. Run LVGL calls on the LVGL/UI thread. TFT menus animate selection colors and vertical scrolling at up to approximately 30 FPS; LVGL menus animate scrolling natively. TFT row taps select and a separate activation confirms; LVGL row taps select and activate. All ten examples passed maintainer regression testing on CYD on December 14, 2026.

### Toast notifications

See [Toast integration and test guide](docs/Toast.md) and the `Toast_TFT` / `Toast_LVGL` examples. Both standalone and integrated toast examples passed maintainer CYD testing. All ten examples passed regression testing on December 14, 2026.

### Real-time scrolling graph

See the [Scrolling Graph integration and test guide](docs/ScrollingGraph.md). Both renderers use the same 120-sample history, configurable sample/frame timing, optional autoscale and smooth interpolation. The four examples default to a synthetic telemetry source; replace the demo value with your own readings. Call `graph.push(value)` at regular intervals and `graph.update()` from the UI loop. Change `graph.style.trace` and call `graph.invalidate()` to customize colors. The LVGL display must already be initialized; the TFT graph checks its sprite allocation.

### Slider Controls

See the [Slider Controls integration and test guide](docs/Slider.md). Both backends share a stepped integer model. The CYD examples use touch, while the original T-Display examples use GPIO0/35 with nonblocking debounce and hold-to-repeat. Configure widget style before `begin()`, call `setValue()` or `adjust()`, and register `onChange()` for real settings. TFT uses a small RGB565 track sprite and direct fallback; LVGL uses its native slider. All four integrated examples passed maintainer hardware testing.

## Integration notes and limitations

See [Known limitations and development backlog](KNOWN_LIMITATIONS.md) for tracked improvements.

- TFT radial gauge: check `begin()` for invalid geometry. The RGB565 band buffer reduces nominal sprite storage from 60,552 to 13,920 bytes at radius 85 (77% less); if allocation fails, drawing falls back to the TFT directly. Use `isBuffered()` and `bufferBytes()` to inspect the mode. Direct drawing may flicker and resets the viewport/text settings; reserve the gauge rectangle on a full-screen viewport. The maintainer confirmed smooth buffered animation, correct direct rendering with minor flicker, and repeated mode switching on CYD. See [TFT gauge validation](docs/TFTGauge.md).
- TFT navigation menu: check `begin()` for invalid geometry; the reusable RGB565 row sprite uses 25,536 nominal pixel bytes in the four-row CYD examples (75% less than the original full-menu sprite). It automatically falls back to direct drawing if allocation fails. Selection-only changes repaint only affected rows. The maintainer confirmed smooth, flicker-free buffered scrolling beyond the fourth row and successful mode switching on CYD. Direct scrolling may flicker and resets the viewport/text settings. Set `style.duration` to customize timing or zero for instant updates. See [TFT menu validation](docs/TFTMenu.md).
- Scrolling Graph: the TFT version uses an 8-bit panel sprite with no direct fallback; check `begin()`. LVGL uses a custom plot and partial display buffer. Regular sampling is needed for smooth motion; the trace is up to one sample behind the live label. See [Scrolling Graph limitations](docs/ScrollingGraph.md#memory-and-limitations).
- Slider: check geometry and buffer mode; TFT direct fallback may flicker, CYD calibration is board-specific, and LVGL parent/widget lifetime rules apply. See [slider limitations](docs/Slider.md).
- Keep widget sizes and coordinates within the display and provide valid positive dimensions and finite gauge ranges. Use finite thresholds.
- LVGL gauge: call `end()` before recreating the gauge or deleting its parent. The widget does not track external parent deletion.
- Configure `lv_conf.h` for LVGL v9, enabling switch, arc, label, slider and button widgets and RGB565 for the supplied CYD examples.
- Example touch calibration is CYD-specific. The slider includes a reusable debounced two-button adapter; generic encoder drivers are not included.
- Automated compilation uses the pinned dependency versions documented below. Check the Actions run before treating a change as compile-verified. Hardware testing is maintainer-reported.

## Repository layout

```text
ESP32-UI-Kit/
├── assets/                 # Illustrative component previews
├── src/
│   ├── Flex_ESP32_UI_Kit_TFT.h # TFT_eSPI public entry point
│   ├── ATOMNFT_TFT.h      # Compatible TFT_eSPI implementation
│   ├── Flex_ESP32_UI_Kit_LVGL.h # LVGL public entry point
│   ├── ATOMNFT_LVGL.h     # Compatible LVGL implementation
│   ├── GaugeModel.h       # Shared gauge state/animation
│   ├── TFTGauge.h         # RGB565 bands and direct fallback
│   ├── MenuModel.h        # Shared navigation model
│   ├── TFTToggle.h        # TFT-only toggle widget
│   ├── LVGLToggle.h       # LVGL-only toggle widget
│   ├── MenuItem.h         # Shared menu item type
│   ├── TFTMenu.h          # Reusable TFT menu
│   ├── LVGLMenu.h         # Reusable LVGL menu
│   ├── ToastModel.h       # Shared toast queue/timing
│   ├── TFTToast.h         # TFT toast widget
│   ├── LVGLToast.h        # LVGL toast widget
│   ├── GraphModel.h       # Shared scrolling graph history/animation
│   ├── TFTGraph.h         # RGB332 sprite graph
│   ├── LVGLGraph.h        # LVGL custom plot
│   ├── SliderModel.h      # Stepped value and button model
│   ├── TFTSlider.h        # Animated track sprite
│   └── LVGLSlider.h       # Native LVGL slider
├── examples/
│   ├── AnimatedToggle/
│   ├── AnimatedMenu_TFT/
│   ├── AnimatedMenu_LVGL/
│   ├── RadialGauge_TFT/
│   ├── RadialGauge_LVGL/
│   ├── AnimatedToggle_LVGL/
│   ├── NavigationMenu_TFT/
│   ├── NavigationMenu_LVGL/
│   ├── Toast_TFT/
│   ├── Toast_LVGL/
│   ├── RadialGauge_TDisplay_TFT/
│   ├── RadialGauge_TDisplay_LVGL/
│   ├── AnimatedToggle_TDisplay_TFT/
│   ├── AnimatedToggle_TDisplay_LVGL/
│   ├── NavigationMenu_TDisplay_TFT/
│   ├── NavigationMenu_TDisplay_LVGL/
│   ├── Toast_TDisplay_TFT/
│   ├── Toast_TDisplay_LVGL/
│   ├── ScrollingGraph_TFT/
│   ├── ScrollingGraph_LVGL/
│   ├── ScrollingGraph_TDisplay_TFT/
│   ├── ScrollingGraph_TDisplay_LVGL/
│   ├── Slider_TFT/
│   ├── Slider_LVGL/
│   ├── Slider_TDisplay_TFT/
│   └── Slider_TDisplay_LVGL/
├── docs/                   # Integration and hardware test guides
├── tests/                  # Host regression tests
├── library.properties
├── CHANGELOG.md
└── LICENSE
```

## Automated Arduino compilation

The [Arduino compilation workflow](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/workflows/arduino-compile.yml) runs on pushes and pull requests targeting `main` or `dev`. It discovers every Arduino example (including future examples) and compiles each as a separate job. With #006 included, the matrix contains 26 example compilation jobs, plus discovery and the host regression job (gauge/menu and slider). All 28 jobs passed on the [slider implementation commit](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52385900714). All 28 jobs also passed after the Flex rebranding merge ([main CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52431020797)). Previously all 24 jobs passed on the [graph implementation commit](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50678158373). Check the current commit's run before merging. The primary sketch must match its folder name. Use the `_LVGL` suffix for LVGL examples.

| CI dependency | Pinned version |
|---|---|
| Arduino CLI | 1.2.2 |
| Arduino-ESP32 | 3.0.7 |
| TFT_eSPI | 2.5.43 |
| XPT2046_Touchscreen | 1.4.0 |
| LVGL (LVGL jobs only) | 9.2.2 |

CI uses ESP32 Dev Module (`esp32:esp32:esp32`). Examples with `_TDisplay_` in the folder name use the pinned TFT_eSPI Setup25 ST7789 configuration; the other examples retain the CYD ILI9341 setup with HSPI display and separate VSPI touch. LVGL uses RGB565. Display and LVGL configuration is created in the runner's temporary sketchbook, not in the checked-out library. For local reproduction, see the dependency and setup steps in [the workflow](.github/workflows/arduino-compile.yml).

Compilation checks do not replace board testing, validate touch calibration, or establish support for other hardware. See individual Actions job logs for errors and memory-use reports.

## Development workflow

- **`main`**: stable library releases.
- **`dev`**: working implementations, fixes and new components.
- Each new component should arrive with a reusable implementation, an Arduino `.ino` example, dependencies, hardware setup notes and a test checklist.
- Changes are promoted from `dev` to `main` **after compilation, hardware validation and review**. Draft examples are not equivalent to stable releases.

## Contributing

Issues, bug reports, board-specific improvements and tested examples are welcome. Include your **board model, ESP32 core version, TFT_eSPI/LVGL versions, compiler output, and steps to reproduce**. Pull requests should target `dev`.

## License

MIT © 2026 ATOMNFT. See [LICENSE](LICENSE).

---

<p align="center"><strong>Flex_ESP32_UI_Kit</strong> · Created by ATOMNFT · Designed for makers, embedded developers and practical ESP32 firmware projects.</p>
