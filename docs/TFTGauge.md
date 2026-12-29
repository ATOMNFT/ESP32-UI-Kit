# TFT radial gauge memory optimization (#3)

**Flex_ESP32_UI_Kit — Created by ATOMNFT**


The original radius-85 gauge allocated a 174 × 174 RGB565 sprite (60,552 pixel bytes). The new renderer reuses a 174 × 40 RGB565 band (13,920 pixel bytes, 77.0% less); all original RGB565 colors are retained. Actual heap usage also includes TFT_eSPI allocation overhead and 544 bytes of precomputed ring coordinates stored in the gauge object. If the band allocation fails, the gauge renders directly, without a gauge sprite.

## API
- Existing `begin(cx, cy, radius, unit)` tries the band buffer and automatically falls back. A false return now means invalid geometry (radius below 30 or rectangle outside the display).
- `begin(cx, cy, radius, unit, false)` forces direct mode; true retries buffering.
- `isBuffered()` reports the actual mode, `bufferBytes()` reports nominal pixel storage, and `end()` releases the sprite without erasing the display.
- Call on an initialized display with its full-screen viewport active. Reserve the gauge rectangle; direct drawing clears it and can flicker. Direct mode resets the TFT viewport and changes text settings; restore any custom settings before drawing other UI. Do not copy the gauge object or change display rotation without reinitializing it.

## Automated tests
The host C++ regression uses a clipped raster stub and an injected `createSprite()` allocation failure. It checks band dimensions, coverage, matching direct/banded ring geometry and text placement (mock text rectangles), fallback, recovery, invalid geometry, repeated initialization/end and redraw suppression. It does not exercise real TFT_eSPI font rasterization, memory fragmentation or SPI timing. Run:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -I tests/tft_gauge/stubs -I src tests/tft_gauge/test_gauge.cpp -o /tmp/tft-gauge-test
/tmp/tft-gauge-test
```

The Arduino CI matrix compiles all actual examples using the pinned dependencies.

## CYD hardware checklist
1. Upload `examples/RadialGauge_TFT/RadialGauge_TFT.ino` with your usual ILI9341 configuration. Open Serial Monitor at 115200 baud.
2. Confirm it reports RGB565 bands and 13920 bytes under normal heap conditions, with smooth animation and unchanged track, threshold colors, value and label. Look for horizontal seams and clipped text.
3. Send `d` to force the same direct rendering path used after allocation failure. Confirm it reports direct mode and 0 sprite bytes; animation and colors work without stale pixels, corruption or reboot. Some flicker is possible.
4. Send `b` to retry the buffer. Repeat transitions several times, checking the display and serial output.
5. Confirm normal/ warning/critical thresholds, decreases and repeated values. Run the other nine examples as regression checks.
6. Record the board, core/library versions, any visible flicker, and the result before merging.

Forced direct mode exercises the fallback rendering on hardware without deliberately exhausting ESP32 heap. Automatic allocation-failure selection is covered by the host test.

## Maintainer hardware result
On CYD, the maintainer confirmed the reported 13,920-byte buffered and zero-byte direct modes, smooth buffered animation, correct direct rendering with minor flicker, and repeated buffer reallocation/mode switching. GitHub Actions run 3 passed the full compile matrix and gauge host regression. The fallback's minor flicker remains documented.
