# Original TTGO T-Display validation (#7)

**Flex_ESP32_UI_Kit — Created by ATOMNFT**


**Status (v0.4.0):** all ten dedicated examples have maintainer-reported hardware testing on the original T-Display (eight from v0.3.0 plus two scrolling graph examples). All 22 example compilations passed [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50678158373) on the graph implementation commit. TFT gauge minor flicker and direct redraw artifacts remain known limitations. Some individual checklist observations and exact hardware/toolchain revisions were not separately logged. These sketches target the original ESP32 T-Display with 135 × 240 ST7789, not T-Display S3 or other variants.

## Setup

- Select the board matching your original T-Display in Arduino IDE (CI uses the generic ESP32 Dev Module target).
- In your own TFT_eSPI library select only `User_Setups/Setup25_TTGO_T_Display.h` in `User_Setup_Select.h`, or an equivalent known-working setup. Back up your current selection first. Do not change the UI Kit source.
- Standard Setup25 uses MOSI 19, SCLK 18, CS 5, DC 16, RST 23 and backlight GPIO 4 (active HIGH), with ST7789, 135 × 240 and CGRAM offsets. Confirm against your hardware/configuration.
- Landscape rotation 1 must report 240 × 135 on Serial at 115200 baud. No XPT2046 touch controller is required.
- TFT_eSPI 2.5.x, plus LVGL 9.2.x for the LVGL sketch; configure LVGL for RGB565 as in the CYD examples. CI uses pinned versions and copies Setup25 only for folder names containing `_TDisplay_`.
- If using separate Arduino sketchbooks, install the development library into the intended sketchbook only. Restore the CYD TFT_eSPI setup when returning to CYD projects.

## Stage 1 — radial gauge

| Example | Configuration |
|---|---|
| `RadialGauge_TDisplay_TFT` | Radius 60, centered, 9,920 nominal RGB565 band bytes; direct fallback uses 0 pixel-buffer bytes |
| `RadialGauge_TDisplay_LVGL` | Diameter 120, 240 × 20 RGB565 partial display buffer (9,600 bytes) |

For each example:
- Compile and upload.
- Verify the display is 240 × 135, properly oriented, and the gauge is centered without clipping or incorrect colors.
- Confirm values animate continuously, change threshold colors, and wrap around the 0–100 range without resets.
- Run for at least one minute and log board/core/library versions and observations.

TFT only: send `d` then `b` repeatedly in Serial Monitor; check that direct mode reports 0 bytes, buffered mode reports 9,920 bytes, and both render correctly. Note any flicker separately. If allocation falls back to direct, report it rather than assuming buffered mode passed.

## Maintainer-reported results — 2026-12-19

- TFT gauge: boot and 240 × 135 landscape confirmed; entire gauge centered and visible, threshold colors correct.
- Serial mode switching confirmed: buffered mode 9,920 nominal pixel bytes, direct mode 0 bytes, then buffered mode restored.
- Buffered mode exhibits a tiny amount of flicker; direct mode exhibits more noticeable color/redraw artifacts. Buffered mode remains the preferred renderer.
- [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50545291906) passed for the implementation commit.
- LVGL gauge: maintainer reports smoother animation than TFT. Centering, clipping, threshold colors, extended runtime and exact local toolchain versions are not yet explicitly confirmed.

## Stage 2 — animated toggle (TFT and LVGL tested)

Examples: `AnimatedToggle_TDisplay_TFT` and `AnimatedToggle_TDisplay_LVGL`. Both use the original board's two active-low buttons and display demo states only (no actual Wi-Fi/alert operations).

| GPIO | Action | Initial state |
|---|---|---|
| 0 | Toggle WiFi demo | OFF |
| 35 | Toggle Alerts demo | ON |

The [official original T-Display pinout](https://wiki.lilygo.cc/products/t-display-series/t-display/) identifies the two GPIOs. GPIO0 uses `INPUT_PULLUP`; GPIO35 is input-only and relies on the board's external pull-up. Release GPIO0 while resetting or uploading because it is a boot strap. Each example uses a 30 ms nonblocking debounce and one state change per press. No extra button library or touch driver is required.

Test both examples at 115200 baud:
- Verify both toggles and labels fit on the 240 × 135 display.
- Press GPIO0, then GPIO35; confirm only the corresponding toggle changes and prints a single state callback.
- Hold each for two seconds: no repeats. Release and press again: one new callback.
- Try rapid separate presses (allow 30 ms for each press/release), both buttons together, and alternating presses during animation.
- Observe animation, colors, clipping, responsiveness and flicker; compare TFT with LVGL. Run for at least one minute and note resets.
- Initial serial output reports OFF for WiFi and ON for Alerts; verify that pressing either button changes only its demo state.

### Maintainer-reported toggle results — 2026-12-19

- TFT: 240 × 135 boot, both GPIO0 and GPIO35 button callbacks, independent ON/OFF transitions and return to initial states confirmed via Serial.
- Maintainer confirmed the display, transitions and held-button behavior looked good in response to the targeted checks.
- [Arduino compilation](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50546640304) passed for the new examples. Maintainer subsequently reported the LVGL version working great as well; individual LVGL long-hold and rapid-press checks were not separately reported.

## Stage 3 — navigation menu (TFT and LVGL tested)

Examples: `NavigationMenu_TDisplay_TFT` and `NavigationMenu_TDisplay_LVGL`. Three visible rows (224 × 28 each) and seven menu items, with existing widget navigation, scrolling and activation callbacks. TFT nominal row buffer is 12,544 bytes (direct fallback 0); LVGL partial RGB565 display buffer is 9,600 bytes.

| Input | Action |
|---|---|
| GPIO0 short press/release | Up (wraps first to last) |
| GPIO35 short press/release | Down (wraps last to first) |
| GPIO35 hold 500 ms | Activate once; release does not move down |
| GPIO0 hold | No action |
| Serial `u/n/s` | Up/down/activate |
| Serial `0/a` | Disable/enable subsequent animations |
| TFT-only Serial `d/b` | Direct/buffered rendering |

Buttons use 30 ms nonblocking debounce. The short event is deferred until release so a hold never triggers a second selection operation. Release GPIO0 before resetting/uploading. No real actions are executed; activation prints the selected label.

Test both at 115200 baud:
- Verify three whole rows, visible header/footer, correct selection colors and no clipping.
- Short press GPIO35 repeatedly past the third row, then GPIO0 back through the list; verify each selection and smooth scroll. Check wrapping at both ends.
- Hold GPIO35 for at least 2 seconds; expect one `Activated: ...` callback and no extra selection on release. A short GPIO35 tap must not activate.
- Try short presses during scrolling and rapid separate presses (allow debounce time); note any missed/duplicate events or resets.
- TFT: switch between `d` and `b` while scrolling; expect 0 and 12,544 bytes respectively, and no selection reset; compare flicker. LVGL: verify native scrolling with animation enabled and instant scrolling with animation disabled.
- Note behavior and toolchain versions after running at least one minute.

### Maintainer-reported navigation results — 2026-12-19

- Maintainer reports both TFT and LVGL navigation examples did great on the original T-Display after the requested hardware tests.
- Individual button hold, wrap, rendering-mode and extended-run results were not separately logged.
- [Arduino compilation](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50549304122) passed for the implementation commit.

## Stage 4 — toast notifications (TFT and LVGL tested)

Examples: `Toast_TDisplay_TFT` and `Toast_TDisplay_LVGL`. Centered 224 × 48 toast at y=8, separate title/status area and 30 ms debounced buttons. LVGL display buffer: 9,600 bytes. TFT retains its direct drawing implementation.

| Input | Action |
|---|---|
| GPIO0 or Serial `q` | Queue next type: INFO → SUCCESS → WARNING → ERROR |
| GPIO35 or Serial `x` | Request dismissal of the fully visible toast |

Demo starts empty and shows next type and pending FIFO count. Six pending entries plus one active toast; a full queue rejects new items and retains the next type for retry. Visible hold is 2.5 seconds, excluding animation. The existing model ignores dismissal during entry/exit or while idle; serial reports an attempt, not guaranteed dismissal. No real network, battery or settings operations occur.

Test both at 115200 baud:
- Press GPIO0 four times, allowing each toast to display; confirm type, message, color and FIFO order. Check readability and clipping.
- Observe automatic dismissal, then press GPIO35 during a fully visible toast; confirm early dismissal and transition to the next queued notification.
- Press rapidly or send repeated `q` characters to fill the queue. Confirm 6/6 pending, full rejection, then FIFO draining without overwriting older items.
- Hold either button; verify one request per press and normal operation after release. Try dismissal when idle; no crash or change expected.
- Watch title/status area for stale pixels, flicker and clipping; verify pending counts return to zero. Run for one minute and record observations.

### Maintainer-reported toast results — 2026-12-19

- Maintainer reports that both TFT and LVGL toast examples passed and everything appears good after the requested hardware tests.
- Individual queue overflow, timing and extended-run observations were not separately logged.
- [Arduino compilation](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/50552333928) passed for the implementation commit.

## v0.3.0 completion status (historical)

All four v0.3.0 components have been tested on the maintainer's original 240 × 135 TTGO T-Display (eight dedicated examples). The exact board revision and local IDE/core/library versions have not been reported. The v0.3.0 support claim is limited to these eight examples with these limitations recorded; do not infer support for other T-Display variants or unreported checklist items. Preserve existing CYD examples and core widgets.

## Stage 5 — scrolling graph (#005), TFT and LVGL tested

The two original T-Display standalone v1.0.4 graph sketches passed maintainer hardware testing, alongside their CYD counterparts. v0.4.0 adds `ScrollingGraph_TDisplay_TFT` and `ScrollingGraph_TDisplay_LVGL` using the shared library model, with the same board setup and synthetic telemetry. On 2026-12-20 the maintainer confirmed both integrated examples passed alongside both CYD examples. All four graph Arduino compilations passed. Individual checklist observations and exact integrated test toolchain revisions were not separately reported. See the [Scrolling Graph guide](ScrollingGraph.md) for setup, memory requirements and checklist. No buttons or touch needed.

**v0.4.0 completion:** five components and ten dedicated examples now have maintainer-reported hardware testing on the original TTGO T-Display. The previous eight examples retain their original validation; no retest of those eight is implied by this graph test round.

## Stage 6 — Slider Controls (#006), TFT and LVGL tested

The two original T-Display standalone v1.0.0 slider tests passed maintainer hardware testing on 2026-12-28. Integrated examples `Slider_TDisplay_TFT` and `Slider_TDisplay_LVGL` reuse the stepped model and physical buttons. GPIO0 decreases, GPIO35 increases by 5; 25 ms debounce, 400 ms hold then 100 ms repeat. At the endpoints no further callback occurs. Both held suppress subsequent changes until released. TFT track buffer: 9,856 bytes; LVGL display buffer: 9,600 bytes. Both integrated T-Display examples passed maintainer hardware testing on 2026-12-28; the maintainer reports smoother TFT versions. All 26 Arduino builds and both supporting jobs passed [Arduino CI](https://github.com/ATOMNFT/ESP32-UI-Kit/actions/runs/52385900714) on slider implementation commit `5eae754`. Individual timing measurements were not reported. See [Slider Controls](Slider.md) for exact checklist.
