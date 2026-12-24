# AnalogInOutSerial 類比輸入映射與 PWM 調光

## 簡介

對應 Arduino 官方內建範例 03.Analog 之 AnalogInOutSerial，透過類比腳位 A0 讀取可變電阻的分壓數值，並以 `map()` 將 0 至 1023 映射為 0 至 255，透過 `analogWrite()` 驅動數位第 9 腳紅色發光二極體調光，同時以 115200 波特率將輸入與輸出數值傳送至序列埠。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 紅色發光二極體 | 陽極 | 數位第 9 腳 | PWM 輸出控制亮度 |
| 紅色發光二極體 | 陰極 | 限流電阻 R1 第二端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R1 | 第一端 | GND 接地端 1 | 系統共用參考地線 |
| 可變電阻 | VCC | 5V 電源正極 | 供應分壓電位基準 |
| 可變電阻 | GND | GND 接地端 1 | 系統共用參考地線 |
| 可變電阻 | SIG | 類比腳位 A0 | 輸出 0 至 5 V 連續類比電壓 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph INPUT["可變電阻分壓迴路"]
        VCC["5V 電源正極"]
        POT["可變電阻"]
        GND_POT["GND 接地端 1"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        A0["類比腳位 A0 取樣 0 至 1023"]
        MAP["map 映射為 0 至 255"]
        UART["序列埠 115200 輸出對照數值"]
        PIN9["數位第 9 腳 PWM 輸出"]
    end

    subgraph OUTPUT["LED 調光迴路"]
        LED["紅色發光二極體"]
        R1["220 歐姆限流電阻 R1"]
        GND_LED["GND 接地端 1"]
    end

    VCC -->|紅色電源線| POT
    POT -->|黑色接地線| GND_POT
    POT -->|SIG 類比訊號| A0
    A0 --> MAP
    MAP --> UART
    MAP --> PIN9
    PIN9 -->|綠色訊號線| LED
    LED --> R1
    R1 --> GND_LED
```

## 電路與韌體設計要點

1. **10 位元類比取樣**：透過 `analogRead(A0)` 讀取可變電阻分壓電壓，取得 0 至 1023 的整數讀值 `sensor_val`。
2. **8 位元 PWM 映射**：利用 `map(sensor_val, 0, 1023, 0, 255)` 將 10 位元輸入縮放為 8 位元責任週期數值 `output_val`，透過 `analogWrite(LED, output_val)` 在數位第 9 腳輸出 PWM 調光訊號。
3. **序列埠即時對照**：以 115200 波特率同時印出 `sensor` 與 `output` 數值，方便於 Serial Monitor 觀察類比取樣與 PWM 輸出之間的線性對應關係。
4. **限流保護設計**：發光二極體陰極串聯 220 歐姆電阻 R1 連接至接地端，將順向電流限制在約 13.6 mA 安全範圍內。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 旋轉畫面中的可變電阻旋鈕，Serial Monitor 會即時顯示 `sensor =` 與 `output =` 數值，紅色發光二極體的亮度也會隨之平滑變化。
