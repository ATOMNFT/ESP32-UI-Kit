# Known limitations and development backlog

## v0.2.0 validation

All ten Arduino examples passed maintainer hardware regression testing on the ESP32-2432S028R CYD on 2026-12-14. The later TFT gauge and menu optimizations passed targeted CYD retesting. Automated Arduino compilation and host regression tests are tracked in GitHub Actions. The v0.2.0 release was verified on CYD. On dev, all eight original TTGO T-Display examples now have maintainer-reported hardware testing; see the [validation guide](docs/TTGO-T-Display.md) for scope and outstanding details.

## Rendering limitations

- TFT navigation menu: the four-row CYD demo uses a 25,536-byte RGB565 row buffer (75% smaller than the original full-menu sprite). Buffered scrolling was confirmed smooth and flicker-free on CYD; direct fallback may still flicker.
- TFT radial gauge: the radius-85 demo uses a 13,920-byte RGB565 band buffer (77% smaller). Buffered animation was confirmed smooth; direct fallback may have minor flicker.
- Original TTGO T-Display TFT gauge: a tiny amount of buffered flicker and more noticeable direct redraw artifacts were reported. LVGL gauge was reported smoother.
- CI compilation is not a substitute for hardware testing.

## Remaining hardware validation

| Limitation | Planned improvement | Tracking | Suggested priority |
|---|---|---|---|
| ESP32-C3 Super Mini ST7789 not validated | Board-specific compilation and hardware tests | [#5](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/5) | Medium |
| LilyGO T-Embed not validated | Board-specific compilation and hardware tests | [#6](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/6) | Medium |
| Other T-Display variants and detailed local test metadata unverified | Original 240 × 135 T-Display tested on dev; [documented results](docs/TTGO-T-Display.md) ready for review | [#7](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/7) | Medium |

## Integration cautions

- Check TFT widget allocation results and use valid dimensions.
- Keep menu item arrays and label strings alive while widgets use them.
- Call LVGL widget `end()` before deleting or replacing the parent; use the LVGL UI thread.
- CYD touch calibration is board-specific. External button and encoder drivers are not included.

Hardware validation is planned for future releases. These are proposed priorities, not commitments.
