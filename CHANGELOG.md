# Changelog

## 0.1.0-dev (development snapshot)
- User confirmed all five original examples run on CYD (December 8, 2026).
- Add reusable LVGL toggle and TFT/LVGL navigation classes, plus three new examples; these additions require compile and hardware regression testing.
- TFT menu redraws on selection changes; LVGL menu uses native animated scrolling. Original examples retained.
- Start Arduino library structure.
- Import #001 TFT animated toggle class and standalone example.
- Import #002 standalone TFT and LVGL navigation menu examples and shared model.
- Add #003 radial gauge TFT and LVGL widget classes, gauge model and examples.
- Separate the TFT-only toggle dependency from LVGL header to avoid a mandatory cross-framework include.
- Compilation and physical hardware verification pending; not a stable release.
