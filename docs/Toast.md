# #004 Toast Notifications

**Flex_ESP32_UI_Kit — Created by ATOMNFT**


Standalone prototypes passed maintainer CYD testing (TFT fix on ESP32 core 2.0.10; LVGL v9). Integrated classes and all eight existing examples subsequently passed maintainer CYD hardware regression testing on 2026-12-14 (10/10). Both integrated examples are covered by the passing automated Arduino compilation workflow. Other boards remain unverified.

Use `ATOMNFT::TFT::ToastQueue toasts(tft)` or `ATOMNFT::LVGL::ToastQueue toasts`. Call `begin()` after TFT initialization or `begin(parent)` after LVGL initialization; check the return value. Then `toasts.push(ATOMNFT::ToastKind::Success, "Settings saved", 2500)` and `toasts.update(millis())` each loop. LVGL also requires its timer handler. TFT input adapter calls `hit(x,y)` then `dismiss(now)` on a new touch. LVGL handles touch internally.

Six pending messages plus active; FIFO, rejects newest on full, copies up to 39 bytes (ASCII recommended). Duration is hold time, excluding animation. Tap anywhere on fully visible toast to dismiss. TFT reserves a flat background strip, resets viewport and changes text settings; do not overlay arbitrary content. LVGL slides vertically and must run on UI thread; call end before LVGL shutdown. Keep widget instances alive. Style supplied at construction; adapt dimensions for smaller displays. CYD examples use ILI9341, GPIO21 backlight, XPT2046 SPI 25/39/32/33, rotation 1 and calibration 227..3450 / 289..3469. TFT_eSPI 2.5.x, XPT2046 1.4.x, LVGL 9.x for LVGL example.

## Regression checklist
- Compile and upload each integrated example using existing CYD configuration.
- Check all four types, animation, auto dismissal and full-toast tap.
- Queue multiple items; confirm FIFO and full-queue rejection via Serial.
- Confirm no stale pixels, unexpected resets or touch regressions.
- Recompile and run the previous eight examples.
