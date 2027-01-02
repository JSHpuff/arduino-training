# VirtualColorMixer 三路類比調色數值串流

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 VirtualColorMixer，透過類比腳位 A0、A1、A2 分別讀取三顆可變電阻的分壓數值，經 `map()` 縮放至 0 至 255 後，每 100 毫秒以逗號分隔的 `R,G,B` 純文字格式輸出至序列埠，供電腦端軟體進行虛擬混色顯示。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 可變電阻 R | VCC / GND | 5V / GND 接地端 1 | 供應分壓電位基準 |
| 可變電阻 R | SIG | 類比腳位 A0 | 讀取紅色通道數值 |
| 可變電阻 G | VCC / GND | 5V / GND 接地端 1 | 供應分壓電位基準 |
| 可變電阻 G | SIG | 類比腳位 A1 | 讀取綠色通道數值 |
| 可變電阻 B | VCC / GND | 5V / GND 接地端 1 | 供應分壓電位基準 |
| 可變電阻 B | SIG | 類比腳位 A2 | 讀取藍色通道數值 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph INPUT["三組可變電阻輸入"]
        POTR["可變電阻 R，接 A0"]
        POTG["可變電阻 G，接 A1"]
        POTB["可變電阻 B，接 A2"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        ADC["依序取樣 A0、A1、A2，間隔 1 ms"]
        MAP["map 映射為 0 至 255"]
        UART["每 100 ms 輸出 R,G,B"]
    end

    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 顯示 RGB 數值"]
    end

    POTR --> ADC
    POTG --> ADC
    POTB --> ADC
    ADC --> MAP
    MAP --> UART
    UART -->|UART TX| MON
```

## 電路與韌體設計要點

1. **三通道類比輪詢與穩定延遲**：在連續呼叫 `analogRead(A0)`、`analogRead(A1)`、`analogRead(A2)` 之間插入 `delay(1)`，讓內部類比多工器切換通道時有時間穩定取樣保持電容。
2. **8 位元色碼映射**：透過 `map(..., 0, 1023, 0, 255)` 將 10 位元 ADC 讀值對齊至標準 24-bit RGB 色碼的單通道範圍。
3. **CSV 純文字輸出格式**：以逗號分隔三個整數並以換行符結尾，方便 Processing、Python 或 Serial Monitor 即時解析。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，分別旋轉三顆可變電阻旋鈕，Serial Monitor 會每 100 毫秒更新顯示對應的 `R,G,B` 數值。
