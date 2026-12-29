# Known limitations and development backlog

## v0.5.0 validation

All four standalone slider tests passed maintainer hardware testing on 2026-12-28. All four integrated slider examples passed maintainer hardware testing; the TFT versions were reported much smoother. All 26 Arduino example builds, discovery and host regression passed [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52385900714) on `5eae754`. Exact toolchain revisions and quantitative frame timing were not independently measured. All 28 jobs also passed after the Flex rebranding merge ([post-merge CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52431020797), commit `3704134`). CI and runtime rendering are distinct checks. See [Slider Controls](docs/Slider.md).

## v0.4.0 validation (historical)

The maintainer confirmed all four standalone v1.0.4 graph tests and all four integrated scrolling graph hardware tests passed on 2026-12-20 (CYD and original TTGO T-Display, TFT_eSPI and LVGL). All 22 Arduino example compilations passed on the graph implementation commit `029b9cf`; the existing examples retain their prior hardware validation. See the [graph guide](docs/ScrollingGraph.md) for scope, memory constraints and checklist. Exact toolchain revisions and individual observations for the integrated tests were not separately reported.

## v0.3.0 validation (historical)

All ten Arduino examples passed maintainer hardware regression testing on the ESP32-2432S028R CYD on 2026-12-14. The later TFT gauge and menu optimizations passed targeted CYD retesting. Automated Arduino compilation and host regression tests are tracked in GitHub Actions. The v0.2.0 release was verified on CYD; the core source and CYD sketches are unchanged in v0.3.0. All eight original TTGO T-Display examples have maintainer-reported hardware testing, and all 18 examples passed CI on the implementation commit. See the [validation guide](docs/TTGO-T-Display.md) for scope and outstanding details.

## Rendering limitations

- TFT navigation menu: the four-row CYD demo uses a 25,536-byte RGB565 row buffer (75% smaller than the original full-menu sprite). Buffered scrolling was confirmed smooth and flicker-free on CYD; direct fallback may still flicker.
- TFT radial gauge: the radius-85 demo uses a 13,920-byte RGB565 band buffer (77% smaller). Buffered animation was confirmed smooth; direct fallback may have minor flicker.
- Original TTGO T-Display TFT gauge: a tiny amount of buffered flicker and more noticeable direct redraw artifacts were reported. LVGL gauge was reported smoother.
- Scrolling Graph: TFT uses a contiguous 8-bit sprite allocation without direct fallback; nominal panel storage is 66,144 bytes on CYD or 24,824 on the original T-Display. LVGL uses a partial buffer plus its object/draw memory. Fixed single-series history, regular sample cadence and up-to-one-sample trace latency apply to both. Large numeric labels may clip. Standalone v1.0.4 and all four integrated graph examples passed maintainer-reported hardware testing. See [graph guide](docs/ScrollingGraph.md).
- Slider Controls: TFT track sprite allocation uses 12,320 bytes (CYD) or 9,856 bytes (T-Display), with direct fallback that may flicker. Label redraw is separate. LVGL partial display buffer uses 12,800 or 9,600 bytes plus LVGL object memory. CYD raw touch coordinates may require calibration. Long labels/units may clip. Button-only sketches assume original T-Display GPIO0/35. Integrated hardware validation passed; direct fallback flicker remains a possible limitation.
- CI compilation is not a substitute for hardware testing.

## Remaining hardware validation

| Limitation | Planned improvement | Tracking | Suggested priority |
|---|---|---|---|
| ESP32-C3 Super Mini ST7789 not validated | Board-specific compilation and hardware tests | [#5](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/5) | Medium |
| LilyGO T-Embed not validated | Board-specific compilation and hardware tests | [#6](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/6) | Medium |

The original 240 × 135 T-Display is hardware-tested for the supplied examples ([#7](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/7)); other T-Display variants and exact local hardware/toolchain revisions remain unverified.

## Integration cautions

- Check TFT widget allocation results and use valid dimensions.
- Keep menu item arrays and label strings alive while widgets use them.
- Call LVGL widget `end()` before deleting or replacing the parent; use the LVGL UI thread.
- CYD touch calibration is board-specific. Original T-Display examples include onboard button adapters; generic external button and encoder drivers are not included.

Hardware validation is planned for future releases. These are proposed priorities, not commitments.
