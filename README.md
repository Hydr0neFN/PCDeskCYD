**English** · [繁體中文](README.zh-TW.md)

# PCDeskCYD

PCDeskCYD is a 3-page touchscreen Home Assistant control panel on a Cheap
Yellow Display (ESP32-2432S028). It controls 7 climate, light and fan
entities across three rooms. It is for one specific home setup; see
[Setup](#setup) before you flash it on yours.

<img width="3024" height="2081" alt="image" src="https://github.com/user-attachments/assets/47d75915-9cf5-43b6-af75-a281262daafc" />

## At a glance

| | |
|---|---|
| What I built | A control panel for one home: 7 entities on one board. The 7 entities are set in source files (see [Limits and open items](#limits-and-open-items)). |
| Result | Entity state changes from HA show on screen within ~250ms |
| Stack | PlatformIO + Arduino + LVGL 9 + TFT_eSPI, on ESP32-2432S028 (2.8" 320x240 ST7789, XPT2046 touch, no PSRAM) |
| Link | HA native WebSocket API (`subscribe_trigger`), with a REST fallback for initial state |
| Status | Active |

## How it works

```
            core 0 (ha_net task)              core 1 (LVGL)
 HA <--> WebSocket subscribe_trigger --> g_entities[] --> ui_manager_refresh
 HA <--  REST GET /api/states/<id>   (state)            (every 250ms)
 HA <--  WS call_service             <-- tap on core 1 (queued to core 0)
```

- All WiFi/WebSocket/HTTP I/O runs on a dedicated FreeRTOS task pinned to
  core 0. LVGL/display stays exclusively on core 1.
- Touch handlers on core 1 do not call the WebSocket directly. They queue
  `call_service` requests to the net task.
- On connect, the panel fetches each entity's state once over REST
  (`GET /api/states/<entity_id>`). Live updates come from a scoped
  `subscribe_trigger` WebSocket subscription: one trigger event for the
  7 entity IDs, not every `state_changed` event in HA.
- Taps repaint immediately. If a call fails, the next confirmed HA state
  corrects the screen.

## Features

- **3 room pages** (書房/次臥/廚房) with touch navigation, each showing
  climate, light, and fan entities as live-updating icon tiles
- **Real-time sync**: entity state changes in HA reflect on-screen within
  ~250ms via a scoped `subscribe_trigger` WebSocket subscription
- **Touch control**: toggle lights directly from the room page; tap a
  climate or fan icon to open a full detail page (temperature, HVAC mode,
  fan speed, oscillation, presets)
- **Optimistic UI**: taps repaint immediately, self-correcting from the
  next confirmed HA state if a call fails
- **CJK label support** via a generated Noto Sans TC font subset, mixed
  with Segoe Fluent Icons glyphs for light/AC iconography
- **Dual-core**: all WiFi/WebSocket/HTTP I/O runs on a dedicated FreeRTOS
  task pinned to core 0; LVGL/display stays exclusively on core 1

## Hardware

ESP32-2432S028 ("Cheap Yellow Display", CYD) -- 2.8" 320x240 ST7789 TFT (long mistaken for an ILI9341 clone),
XPT2046 resistive touch, no PSRAM. See [HARDWARE_NOTES.md](HARDWARE_NOTES.md)
for the board-specific driver quirks, WebSocket frame-size limits, and
font pipeline gotchas discovered while bringing this board up -- worth
reading before touching display/touch/font code.

## Setup

1. Copy `include/secrets.h.example` to `include/secrets.h` and fill in
   your WiFi credentials and a Home Assistant long-lived access token
   (**Profile -> Security -> Long-Lived Access Tokens** in HA).
2. Edit `include/config.h` with your HA host/port.
3. Edit the entity list in `src/ha_client.cpp` (`g_entities[]`) and the
   room page files (`src/ui_page_*.cpp`) to match your own HA entities --
   this repo's defaults are wired to one specific home's climate/light/fan
   setup and won't mean anything on a different HA instance.
4. Build and flash with [PlatformIO](https://platformio.org/):
   ```
   pio run -t upload
   ```

## Repo layout

- [`PLAN.md`](PLAN.md) -- the original implementation plan, milestone by
  milestone (M1 display bring-up through M7 detail pages), kept updated
  as the actual implementation diverged from the initial design
- [`HARDWARE_NOTES.md`](HARDWARE_NOTES.md) -- board-specific findings:
  display driver selection, the WebSocket library's 15KB frame cap and
  why `get_states` doesn't work on this stack, CJK/icon font pipeline
  gotchas, screen-tearing constraints
- `src/ha_client.cpp` -- WiFi/WebSocket/REST, entity state, `call_service`
- `src/ui_manager.cpp` + `src/ui_page_*.cpp` -- room pages, nav, live
  state -> icon binding
- `src/ui_detail_climate.cpp` / `src/ui_detail_fan.cpp` -- full-screen
  control overlays
- `include/` -- `config.h` (HA host/port), `ha_entities.h`, `lv_conf.h`,
  and the gitignored `secrets.h`
- `lib/`, `test/` -- placeholder READMEs from the PlatformIO template

## Limits and open items

- The default entity list is wired to one home. On a different HA
  instance, you must edit `g_entities[]` and the room page files first.
- `src/ha_client.cpp` includes `secrets.h`. If
  `include/secrets.h.example` is missing from your checkout, create
  `include/secrets.h` with `WIFI_SSID`, `WIFI_PASS` and `HA_TOKEN`
  (see [`PLAN.md`](PLAN.md), Milestone 2).
- On this library stack, `get_states` does not work over the WebSocket.
  The 15KB frame cap and its cause are in
  [`HARDWARE_NOTES.md`](HARDWARE_NOTES.md).
- Brightness sensor, OTA updates and multiple HA instances are outside
  v1 scope (see [`PLAN.md`](PLAN.md)).

## License

MIT -- see [LICENSE](LICENSE).
