# TACH status

## 2026-12-18 · Display-only cleanup

Branch: `feature/tach-cleanup`. Main baseline: `fa7a123c4e65bc7cfe341f89ac9a99ff7dc512f4`.
User authorized the same cleanup as SPEEDO for the remaining three gauges,
while preserving all visuals and demo behavior. No change to Base-4Inch,
Gateway, CAN-Simulator, SPEEDO or another gauge is included in this repository.

### Implemented

- main/main.c now owns only the existing BSP display initialization, UI startup
  and demo timer. GAUGE_DEMO_MODE=1 remains mandatory; disabling it explicitly
  fails compilation until a reviewed Gateway receiver is implemented.
- Removed direct multi-ECU CAN autodetection/JSONs, analog acquisition and sensor
  calibrations, tach GPIO/ISR capture and inferred gears, GPS/TinyGPSPlus,
  UART forwarding, lap timing and local NVS mileage accumulation/save code.
- Removed unused legacy component.mk, alternate UI CMake and DBC converter;
  simplified source/include lists and removed obsolete protocol-list generation.
- Preserved all screen source, artwork, fonts, boot assets, needle geometry and
  unchanged-value/pixel caching, DSI wrapper/link flags, BSP and tracked config.
- Preserved 0 to 6500 to 0 RPM over 30 seconds, the existing 0.20 smoothing filter,
integer RPM readout and demo gears 1 through 8 changing every 3 seconds.
- Kept the 10 ms callback, two DMA partial buffers, BSP buffer size, backlight-off
  call, 100 ms delay and final 50 percent brightness.
- No vehicle acquisition, communications, persistent accounting or live mode.
TACH no longer reads NVS odometer values or updates the old hidden speed/odo
labels. Those labels remain hidden and all visible rendering is unchanged.

### Verification

- Host C11 warnings-as-errors tests passed: old and new visible demo outputs
  match over 12001 consecutive 10 ms ticks, covering 120 seconds, four sweep
  periods and five TACH 24-second gear cycles. Bounds and startup config checked.
- 29 retained visual/BSP/display/config files are byte-identical to main.
- CMake source and asset paths exist; obsolete dependency references removed.
- git diff --check passed.
- ESP-IDF is unavailable here: firmware build NOT run. Fake BSP/LVGL calls do
  not prove SDK linkage, rendered pixels, FPS, CPU usage or board behavior.
- No flash, serial session, physical traffic or persistent-record writes.
- SPEEDO's visual/FPS acceptance applies only to SPEEDO, not this new build.

### VS Code handoff

1. Save local work, fetch and check out `feature/tach-cleanup` in TACH.
2. Build with idf.py build in ESP-IDF 5.5.6 for esp32p4. Preserve local sdkconfig,
   COM selection, dependency versions, partition and board configuration.
3. After authorized flashing, compare visuals, demo timing and FPS/CPU against
   the previous TACH image over at least 60 seconds. Record revision/results.
4. Retain this cleanup separately from main pending acceptance.
5. Add Gateway reception only after coordinating transport, layout, units,
   source validity/expiry, page control and authoritative trip/odometer ownership.

Run `python tests/run_host_tests.py` for source checks. The test-only baseline
callback is not linked into firmware; its old hidden-label dependencies are
stubbed where needed. Future live data must not initialize or alter production
records with demo values. No Gateway-to-display protocol is introduced here.
