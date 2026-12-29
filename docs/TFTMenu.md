# TFT Navigation Menu animation (#2)

**Flex_ESP32_UI_Kit — Created by ATOMNFT**


The TFT menu now eases selection color and vertical scroll position over 220 ms by default, with frame updates limited to about 30 FPS. Logical selection updates immediately, so callbacks from `activate()` do not wait for rendering. Call `update()` frequently from the main loop; do not add blocking delays. Rapid inputs retarget from the current interpolated position. Large jumps spanning at least a visible page snap rather than scroll through unrelated rows.

## API and integration
- Existing `begin(left, top, width, rowHeight)`, `select()`, `move()`, `input()`, and `activate()` remain available. Invalid geometry returns false; a valid rectangle is required on a full-screen viewport.
- `style.duration` sets milliseconds for subsequent transitions; zero disables animation.
- `begin(left, top, width, rowHeight, false)` forces direct rendering; true attempts sprite allocation and falls back automatically. `usesSprite()` and `isAnimating()` report the actual renderer and animation state.
- A single reusable RGB565 row sprite replaces the original full-menu sprite after CYD testing exposed direct-mode flicker. For the 304 × 168 example, nominal pixel storage falls from 102,144 bytes to 25,536 bytes (304 × 42, 75% less); `bufferBytes()` reports actual allocated pixel storage (excluding allocator overhead). During scrolling each row is painted fully then only its visible slice is transferred. For color-only changes both renderers repaint only rows with changed RGB565 colors. Call `invalidate()` when external drawing or style/item changes require a full repaint. Direct mode uses no menu sprite and can still flicker when scrolling; it clips partial rows and resets viewport/text settings. Restore custom settings before drawing other UI. Use fonts that fit within the row.
- Tap selects the row as last rendered. A moving row under a held finger cancels the tap when its identity changes; activate separately. External navigation cancels the pending row press. Keep item storage alive.
- LVGL implementation remains unchanged.

## Automated tests
The host regression injects an allocation failure, checks animation timing, midpoint colors, clipping (mock raster), parity between sprite/direct drawing, scrolling, rapid input, wrap, touch selection/cancellation, immediate callbacks, disabled animation, idle redraw suppression, rollover and allocation recovery. Real TFT_eSPI font/round-rectangle rasterization and SPI timing still require hardware testing.

## CYD hardware checklist
Upload either `NavigationMenu_TFT` (220 ms) or `AnimatedMenu_TFT` (300 ms). Use normal CYD setup and Serial Monitor at 115200 baud.
1. Confirm the menu reports RGB565 row buffer (25,536 bytes) or direct fallback (0 bytes), and footer/header are intact.
2. Confirm selection color fades on UP/DOWN and scrolling when moving beyond the fourth visible row. Test wrap, rapid repeated input, and taps on visible rows. Check the SELECT callback reports the correct label.
3. Send `d` to force direct rendering; repeat navigation and watch for clipped/stale rows or corruption outside the menu. Flicker is still possible during direct scrolling; selection-only updates no longer clear the full menu. Send `b` to retry sprite allocation.
4. Send `0` for instant selection; `a` restores the example's transition duration. Serial `u`, `n`, `s` act as up, down, select.
5. Run regression examples before merging.

Forced direct mode tests the allocation-failure rendering path on hardware without deliberately exhausting heap; automatic allocation failure is injected by the host regression.

## Maintainer hardware result
The CYD initially reported direct mode with the full-menu sprite and visible flicker. With the row-buffer implementation, the maintainer reported 25,536 bytes in RGB565 buffered mode, zero bytes when forced direct, successful mode switching, a selection callback, animation enable/disable, and smooth scrolling beyond the fourth menu item without flicker in buffered mode. Direct-mode scrolling smoothness was not independently confirmed. GitHub Actions run [5](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50540735579) completed successfully (all ten Arduino examples and host regressions).
