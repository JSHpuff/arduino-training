# Graph 序列埠即時數值串流輸出

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 Graph，透過類比腳位 A0 讀取可變電阻分壓數值，每隔 2 毫秒以 115200 波特率透過 `Serial.println()` 輸出單一純數值至電腦端，供 Arduino Serial Plotter 或 Processing 等工具繪製即時波形圖。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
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
        UART["Serial.println 115200 輸出換行數值"]
        DLY["delay 2 毫秒間隔"]
    end

    subgraph HOST["電腦端視覺化工具"]
        PLOT["Serial Plotter / Processing 繪製波形"]
    end

    VCC -->|紅色電源線| POT
    POT -->|黑色接地線| GND_POT
    POT -->|SIG 類比訊號| A0
    A0 --> UART
    UART --> PLOT
    UART --> DLY
```

## 電路與韌體設計要點

1. **純數值換行協定**：輸出格式僅包含十進位數值與 `\r\n` 換行符號，不夾雜任何前綴文字，讓 Serial Plotter 與 Processing 可直接以行切分並解析為 Y 軸座標。
2. **2 毫秒 ADC 穩定間隔**：每次轉換後停頓 2 毫秒，讓內部取樣保持電容於下次轉換前穩定充電，同時維持最高約 500 Hz 的取樣頻率。
3. **115200 高波特率傳輸**：確保數值字串與換行符號可在遠小於 2 毫秒的間隔內完成傳送，避免 TX 緩衝區壅塞。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後開啟 Serial Monitor 或 Serial Plotter，旋轉可變電阻旋鈕即可觀察即時數值與波形變化。
