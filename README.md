**English** · [繁體中文](README.zh-TW.md)

# PCDeskCYD

A small Home Assistant touch panel: three rooms, three air conditioners, three lights and one fan on a 2.8" "Cheap Yellow Display" (ESP32-2432S028). The entity list is written into the source, so treat it as a working example to adapt.

<img src="docs/img/study-page.jpg" width="520" alt="The panel held in one hand, showing the study page: an air conditioner tile at 28°C and off, a pendant light tile lit yellow and on, a wall light tile off, and tabs for three rooms">

*The study page (書房): the living room AC, the pendant light (on) and the wall light (off). The other tabs are the second bedroom and the kitchen.*

| Page | Tiles |
|---|---|
| 書房 study | AC, pendant light, wall light |
| 次臥 second bedroom | AC, light |
| 廚房 kitchen | AC, fan |

Tap a light to toggle it. Tap an AC or the fan for its own page: temperature, mode and fan speed for the AC; speed, preset and oscillation for the fan. After 30 s without a touch the backlight fades out.

## A tap shows at once, the air conditioner answers later

My AC integration goes through a cloud service, and one command took 1.7 to 2.0 s to be confirmed. Waiting for that makes a touch screen feel broken, and repainting from the old value in the meantime makes it flicker. So the panel paints what you asked for, holds it until Home Assistant reports the same value, and gives up after 5 s.

```mermaid
sequenceDiagram
    participant S as Screen (core 1)
    participant N as Net task (core 0)
    participant H as Home Assistant
    S->>S: tap, repaint at once
    S->>N: queue the command
    N->>H: call_service
    H-->>N: new state (AC takes 1.7 to 2.0 s)
    N-->>S: screen reads it every 250 ms
    S->>S: revert if it never matches
```

All network traffic runs on core 0 and all drawing on core 1; a tap only drops a command into a queue.

## What this board taught me

- **One big message kills the WebSocket.** The library drops any frame over 15 KB, before the code sees it. Home Assistant's full state dump is over 100 KB, so the panel looped on connect, request, disconnect. It now fetches its 7 entities one by one over REST and subscribes to changes for only those (`subscribe_trigger`).
- **The display is not what it looked like.** It ran for two months as an ILI9341 clone. It is an ST7789, and the wrong driver had been tinting every dark colour blue, which this light theme hid. [NLDeskCYD](https://github.com/Hydr0neFN/NLDeskCYD)'s dark one gave it away.
- **No sliding page transitions.** The board has no tearing-effect pin wired, so any moving transition shows a tear. Pages switch instantly.

The details, including two silent font failures, are in [HARDWARE_NOTES.md](HARDWARE_NOTES.md). [PLAN.md](PLAN.md) is the original build plan.

## Making it yours

1. Copy `include/secrets.h.example` to `include/secrets.h`: WiFi name, password and a Home Assistant long-lived access token (**Profile → Security**).
2. Set your Home Assistant address in `include/config.h`. The connection is plain HTTP, so keep it on your LAN.
3. Replace the entities in `g_entities[]` (`src/ha_client.cpp`) and in `src/ui_page_*.cpp`. `src/ui_manager.cpp` has arrays sized for exactly 7, and the fan preset names are in `src/ui_detail_fan.cpp`.
4. The Chinese font files hold only the characters used now. New labels need new subsets, or they come out blank.
5. Build and flash:
   ```bash
   pio run -t upload
   ```

The code needs Arduino-ESP32 core 3 (it calls `ledcAttach`), so `platformio.ini` pins [pioarduino](https://github.com/pioarduino/platform-espressif32) 55.03.39 (core 3.3.9). PlatformIO's own `espressif32` 7.x and older ship core 2, which does not have that function.

There are no over-the-air updates and no ambient light sensing. A touch on the dark screen also presses whatever is under your finger.

MIT License, see [LICENSE](LICENSE).

The Noto Sans TC subsets (`src/font_noto_*.c`) are under the SIL Open Font License 1.1, see [licenses/OFL-NotoSansTC.txt](licenses/OFL-NotoSansTC.txt). The two icon glyphs (`src/font_ac_28.c`, `src/font_light_28.c`) come from [Material Design Icons](https://pictogrammers.com/library/mdi/) under the Apache License 2.0, see [licenses/Apache-2.0-MaterialDesignIcons.txt](licenses/Apache-2.0-MaterialDesignIcons.txt).
