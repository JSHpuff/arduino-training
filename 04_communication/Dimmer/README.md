# Dimmer 序列埠控制 LED 調光

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 Dimmer，透過 UART 序列埠接收電腦端輸入的亮度數值，經 `Serial.parseInt()` 解析並以 `constrain()` 限制在 0 至 255 範圍後，透過 `analogWrite()` 控制數位第 9 腳紅色發光二極體的亮度。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 紅色發光二極體 | 陽極 | 數位第 9 腳 | PWM 輸出控制平均亮度 |
| 紅色發光二極體 | 陰極 | 限流電阻 R1 第一端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R1 | 第二端 | GND 接地端 1 | 系統共用參考地線 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 輸入 0 至 255"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        PARSE["Serial.parseInt 解析整數並 constrain 鉗位"]
        FLUSH["while 迴圈清空尾端換行字元"]
        PIN9["數位第 9 腳 PWM 輸出"]
    end

    subgraph OUTPUT["LED 調光迴路"]
        LED["紅色發光二極體"]
        R1["220 歐姆限流電阻 R1"]
        GND["GND 接地端 1"]
    end

    MON -->|UART RX| PARSE
    PARSE --> PIN9
    PARSE --> FLUSH
    PIN9 -->|綠色訊號線| LED
    LED --> R1
    R1 --> GND
```

## 電路與韌體設計要點

1. **開機提示觸發 Wokwi 序列視窗**：在 `setup()` 中先輸出提示字串，確保 Wokwi 模擬環境會自動開啟 Serial Monitor 輸入面板。
2. **整數解析取代單一位元組讀取**：使用 `Serial.parseInt()` 將 Serial Monitor 送出的 ASCII 數字字串轉為整數，並搭配 `constrain(brightness, 0, 255)` 防止超界數值造成異常輸出。
3. **清除尾端殘留字元**：解析完成後透過 `while (Serial.available() > 0) Serial.read();` 讀掉尾端殘留的 `\r` 或 `\n`，避免下一次迴圈誤判為新的 `0` 亮度指令。
4. **限流保護設計**：發光二極體陰極串聯 220 歐姆電阻 R1 連接至接地端，將順向電流限制在約 13.6 mA 安全範圍內。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後於 Serial Monitor 輸入 `0` 至 `255` 並按 Enter，紅色發光二極體會即時調整為對應亮度並回報 `Brightness =` 數值。
