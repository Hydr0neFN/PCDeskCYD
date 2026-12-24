[English](README.md) · **繁體中文**

# PCDeskCYD

一塊小型的 Home Assistant 觸控面板：2.8 吋「Cheap Yellow Display」（ESP32-2432S028），管三個房間的三台冷氣、三盞燈和一台電風扇。實體清單直接寫在原始碼裡，請把它當成一份能動的範例來改。

<img src="docs/img/study-page.jpg" width="520" alt="一手拿著的面板，畫面是書房頁：冷氣磚顯示 28°C、關閉，吊燈磚亮黃色、開啟，坎燈磚關閉，下方是三個房間的分頁">

*書房頁：客廳冷氣、書房吊燈（開）、書房坎燈（關）。另外兩個分頁是次臥和廚房。*

| 分頁 | 圖示 |
|---|---|
| 書房 | 冷氣、吊燈、坎燈 |
| 次臥 | 冷氣、燈 |
| 廚房 | 冷氣、電風扇 |

點燈直接開關。點冷氣或電風扇會進到專屬頁面：冷氣調溫度、模式、風速；電風扇調風速、模式和擺頭。30 秒沒碰，背光就淡出。

## 點下去先變色，冷氣晚點才回話

我的冷氣整合要繞一趟雲端，一個指令要 1.7 到 2.0 秒才收得到確認。傻等的話，觸控螢幕就像壞掉一樣；中途拿舊值重畫又會閃。所以面板先照你按的畫，維持到 Home Assistant 回報相同的值為止，5 秒還對不上就放棄。

```mermaid
sequenceDiagram
    participant S as 畫面 (core 1)
    participant N as 網路任務 (core 0)
    participant H as Home Assistant
    S->>S: 點下去，立刻重畫
    S->>N: 排進佇列
    N->>H: call_service
    H-->>N: 新狀態（冷氣要 1.7 到 2.0 秒）
    N-->>S: 畫面每 250 ms 讀一次
    S->>S: 一直對不上就退回原值
```

網路的事全在 core 0，畫面的事全在 core 1；觸控只負責把指令丟進佇列。

## 這塊板子教我的事

- **一個太大的訊息就能弄斷 WebSocket。** 函式庫會丟掉超過 15 KB 的 frame，程式根本看不到。Home Assistant 的完整狀態超過 100 KB，面板就一直連線、要資料、斷線。現在改成 7 個實體各自走 REST 抓一次，再用 `subscribe_trigger` 只訂閱這 7 個的變化。
- **螢幕晶片不是看起來那顆。** 有兩個月的時間都把它當 ILI9341 相容品在跑。它其實是 ST7789，用錯的驅動把深色全染藍，淺色主題剛好蓋住，換到 [NLDeskCYD](https://github.com/Hydr0neFN/NLDeskCYD) 的深色主題才露餡。
- **換頁不做滑動動畫。** 板子沒接 TE（tearing effect）腳，只要畫面在移動就看得到撕裂線，所以直接切換。

細節寫在 [HARDWARE_NOTES.md](HARDWARE_NOTES.md)，包括兩個字型無聲無息失效的狀況。[PLAN.md](PLAN.md) 是最初的開發計畫。

## 改成你自己的

1. 把 `include/secrets.h.example` 複製成 `include/secrets.h`，填 Wi-Fi 名稱、密碼和 Home Assistant 的長期存取權杖（**Profile → Security**）。
2. 在 `include/config.h` 填 Home Assistant 位址。連線走沒加密的 HTTP，請留在區網內用。
3. 換掉 `g_entities[]`（`src/ha_client.cpp`）和 `src/ui_page_*.cpp` 裡的實體。`src/ui_manager.cpp` 的陣列大小剛好是 7，電風扇的模式名稱寫在 `src/ui_detail_fan.cpp`。
4. 中文字型檔只收了現在用到的字，加新標籤要重做子集，不然那些字會是空白。
5. 編譯燒錄：
   ```bash
   pio run -t upload
   ```

程式呼叫 `ledcAttach`，需要 Arduino-ESP32 core 3，所以 `platformio.ini` 鎖定 [pioarduino](https://github.com/pioarduino/platform-espressif32) 55.03.39（core 3.3.9）。PlatformIO 官方的 `espressif32` 到 7.x 為止都還是 core 2，沒有這個函式。

沒有 OTA，也沒有環境光感測。螢幕暗掉時點一下，手指下面那顆按鈕也會一併被按下去。

採用 MIT License，見 [LICENSE](LICENSE)。

Noto Sans TC 子集（`src/font_noto_*.c`）採用 SIL Open Font License 1.1，見 [licenses/OFL-NotoSansTC.txt](licenses/OFL-NotoSansTC.txt)。冷氣和電燈的圖示（`src/font_ac_28.c`、`src/font_light_28.c`）取自 [Material Design Icons](https://pictogrammers.com/library/mdi/)，採用 Apache License 2.0，見 [licenses/Apache-2.0-MaterialDesignIcons.txt](licenses/Apache-2.0-MaterialDesignIcons.txt)。
