# Known limitations and development backlog

## v0.1.0 baseline

All eight Arduino examples passed maintainer hardware and regression testing on the ESP32-2432S028R CYD. Other boards remain unverified; automated compile checks are implemented on dev, with results tracked in GitHub Actions.

| Limitation | Planned improvement | Tracking | Suggested priority |
|---|---|---|---|
| TFT navigation animation and smaller row buffer validated on CYD; direct scrolling may still flicker | Eased selection/scroll transitions, 75% smaller demo sprite, dirty-row updates and direct fallback | [#2](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/2) | Medium |
| TFT radial gauge optimized and hardware-tested on dev; direct mode has minor flicker | RGB565 band buffer (77% smaller at radius 85), direct fallback and host allocation-failure test | [#3](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/3) | High |
| Arduino CI implemented on dev; verify the latest run before promotion | Pinned Arduino CI for all discovered CYD examples | [#4](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/4) | High |
| ESP32-C3 Super Mini ST7789 not validated | Board-specific compilation and hardware tests | [#5](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/5) | Medium |
| LilyGO T-Embed not validated | Board-specific compilation and hardware tests | [#6](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/6) | Medium |
| TTGO T-Display not validated | Board-specific compilation and hardware tests | [#7](https://github.com/ATOMNFT/ESP32-UI-Kit/issues/7) | Medium |

## Integration cautions

- Check TFT widget allocation results and use valid dimensions.
- Keep menu item arrays and label strings alive while widgets use them.
- Call LVGL widget `end()` before deleting or replacing the parent; use the LVGL UI thread.
- CYD touch calibration is board-specific. External button and encoder drivers are not included.

The first three improvements are candidates for v0.2.0; hardware validation is planned for future releases. These are proposed priorities, not commitments. Update this document as issues are resolved and validated.
