# Calibration 感測器開機動態校正

## 簡介

對應 Arduino 官方內建範例 03.Analog 之 Calibration，於開機後前 5 秒內持續讀取類比腳位 A0 的光敏電阻數值，動態記錄環境極值 `min_val` 與 `max_val`，並在主迴圈透過 `constrain()` 與 `map()` 將讀值縮放至 0 至 255 輸出至數位第 9 腳紅色發光二極體進行 PWM 調光。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 紅色發光二極體 | 陽極 | 數位第 9 腳 | PWM 輸出調光，前 5 秒常亮指示校正 |
| 紅色發光二極體 | 陰極 | 限流電阻 R1 第二端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R1 | 第一端 | GND 接地端 1 | 系統共用參考地線 |
| 光敏電阻感測模組 | VCC 電源端 | 5V 電源正極 | 供應分壓電路工作電壓 |
| 光敏電阻感測模組 | GND 接地端 | GND 接地端 2 | 系統共用參考地線 |
| 光敏電阻感測模組 | AO 類比輸出 | 類比腳位 A0 | 輸出隨照度變化的類比電壓 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph SENSOR["光敏電阻感測模組"]
        VCC["5V 電源正極"]
        LDR["光敏電阻分壓電路"]
        GND_LDR["GND 接地端 2"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        A0["類比腳位 A0 取樣"]
        CAL["前 5 秒記錄 min_val 與 max_val"]
        MAP["constrain 鉗位與 map 映射 0 至 255"]
        PIN9["數位第 9 腳 PWM 輸出"]
    end

    subgraph OUTPUT["LED 負載迴路"]
        LED["紅色發光二極體"]
        R1["220 歐姆限流電阻 R1"]
        GND_LED["GND 接地端 1"]
    end

    VCC -->|紅色電源線| LDR
    LDR -->|黑色接地線| GND_LDR
    LDR -->|AO 類比訊號| A0
    A0 --> CAL
    CAL --> MAP
    MAP --> PIN9
    PIN9 -->|綠色訊號線| LED
    LED --> R1
    R1 --> GND_LED
```

## 電路與韌體設計要點

1. **開機 5 秒動態校正視窗**：在 `setup()` 中點亮數位第 9 腳作為校正指示燈，利用 `while (millis() < 5000)` 持續取樣 A0 並更新 `min_val` 與 `max_val`，5 秒結束後熄滅指示燈進入主迴圈。
2. **鉗位與比例映射**：主迴圈先以 `constrain(val, min_val, max_val)` 截斷超出校正區間的讀值，再透過 `map(val, min_val, max_val, 0, 255)` 映射至 8 位元輸出範圍。
3. **限流保護設計**：發光二極體陰極串聯 220 歐姆電阻 R1 連接至接地端，將順向電流限制在約 13.6 mA 安全範圍內。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後前 5 秒紅色發光二極體常亮，此時拖動光敏電阻照度滑動桿掃過最暗與最亮範圍完成校正；5 秒後進入量測模式，依當前照度控制第 9 腳 PWM 調光輸出。
