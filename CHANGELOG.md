# Changelog

## 0.5.0 — Slider Controls & Flex branding

- Add #006 Slider Controls: shared stepped integer model and nonblocking two-button debounce/repeat controller.
- Add TFT_eSPI track sprite with direct fallback and native LVGL slider with configurable colors, unit, range, step and callbacks.
- Add four CYD/original T-Display examples, test guide, gallery mockup and host regression tests.
- Maintainer confirmed all four standalone sketches passed hardware testing on 2026-12-28 (CYD TFT v1.0.1; CYD LVGL and both TTGO v1.0.0). All four integrated examples passed maintainer hardware testing on 2026-12-28; TFT versions were reported much smoother. All 28 CI jobs (26 Arduino example compilations, discovery, host regression) passed on slider implementation commit `5eae754` ([Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52385900714)).
- Rename the library to Flex_ESP32_UI_Kit — Created by ATOMNFT. Add Flex-named public headers, update example includes and branding, and preserve the legacy headers and namespaces. Widget implementations and demo behavior are unchanged; CI auto-discovers 26 sketches.
- All 28 CI jobs passed after the Flex rebranding and merge into main ([post-merge CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52431020797), commit `3704134`).

## 0.4.0 — 2026-12-20 — Real-Time Scrolling Graph

- Add #005 Real-time Scrolling Graph from standalone v1.0.4: shared fixed-capacity sample model, smooth interpolation, clipped segments and eased autoscale contraction.
- Add TFT_eSPI RGB332 sprite and LVGL v9 custom plot classes with configurable styling, timing and range.
- Add four CYD/original T-Display examples, integration guide, preview and host model regression tests.
- Maintainer confirmed all four standalone v1.0.4 tests and all four integrated graph hardware tests passed (CYD and original TTGO T-Display, TFT_eSPI and LVGL) on 2026-12-20. Individual checklist observations and exact toolchain versions for the integrated retest were not separately logged.
- All 22 Arduino example compilations, workflow discovery and TFT gauge/menu host regression passed on implementation commit `029b9cf` ([Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50678158373)). The graph model host regression also passed locally, including its sanitizer-enabled run. No existing widget implementation or example was changed.

## 0.3.0 — 2026-12-19

- Add original TTGO T-Display TFT and LVGL toast examples with physical-button queue/dismiss actions, compact layouts and pending FIFO diagnostics (#7). Maintainer-reported hardware testing passed; see the T-Display validation guide for qualifications.

- Add original TTGO T-Display TFT and LVGL three-row navigation menu examples with debounced short-press movement, long-press activation and serial diagnostics (#7). Maintainer-reported hardware testing passed; see the T-Display validation guide for qualifications.

- Add original TTGO T-Display TFT and LVGL animated toggle examples with debounced onboard GPIO0/GPIO35 buttons and serial state feedback (#7). Maintainer-reported hardware testing passed; see the T-Display validation guide for qualifications.

- Add separate TFT and LVGL radial gauge examples for the original 240 × 135 TTGO T-Display, board-specific CI setup and a hardware validation checklist (#7). Maintainer-reported hardware testing completed with minor TFT gauge flicker; existing CYD examples and core widgets are unchanged.

- All eight original TTGO T-Display examples tested by maintainer; Arduino CI passed all 18 examples. Exact local hardware/toolchain revisions and selected detailed observations were not separately reported.

## 0.2.0 — 2026-12-19

- Reduce TFT navigation menu sprite storage by 75% in the four-row CYD demo (25,536 vs 102,144 bytes), crop scrolling row transfers and avoid full-menu clears for selection-only updates. Maintainer retest on CYD confirmed the smaller sprite allocates, buffered scrolling beyond row four is smooth and flicker-free, and direct-to-buffered switching works.

- Add nonblocking TFT navigation selection-color and vertical scrolling transitions, configurable duration, rendered-frame touch mapping, and direct-renderer regression tests (#2). Maintainer confirmed selection callback, animation controls and updated buffered scrolling on CYD.

- Optimize TFT radial gauge using RGB565 bands (13,920 vs 60,552 nominal sprite bytes at radius 85), automatic direct fallback, explicit mode selection and host regression testing (#3). Maintainer confirmed smooth buffered rendering, correct direct rendering with minor flicker, and repeated mode changes on CYD.

- Add Arduino CLI CI for all discovered CYD examples (TFT and LVGL), with pinned dependencies and runner-local display configuration (#4).

- Add #004 Toast Notifications: shared FIFO/timing model, TFT and LVGL classes, two CYD examples and illustrative preview.
- Maintainer confirmed both integrated toast examples and all eight existing examples pass CYD hardware regression testing on 2026-12-14 (10/10).

- Automated compilation of all ten examples and host regression tests passed on the development branch after the TFT optimizations.

## 0.1.0 — 2026-12-08

### Added
- Initial Arduino header-only ESP32 UI library with independent TFT_eSPI and LVGL v9 entry points.
- #001 Animated Toggle: TFT and LVGL implementations with state callbacks.
- #002 Navigation Menu: TFT and LVGL reusable classes, shared selection model, touch and external navigation APIs.
- #003 Radial Gauge: TFT and LVGL implementations with animated values and configurable thresholds.
- Eight Arduino example sketches, CYD wiring and setup documentation, illustrative previews and MIT license.

### Validation
- Maintainer confirmed all eight examples compile, upload and run on ESP32-2432S028R CYD, including regression tests after adding the reusable classes.
- Other boards and automated CI compilation are not yet verified.
- TFT menu redraws on selection changes; LVGL menu provides animated scrolling.
