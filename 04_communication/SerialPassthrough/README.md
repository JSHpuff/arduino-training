# SerialPassthrough 序列埠直通轉發

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 SerialPassthrough，使用 Arduino Mega 2560 將 `Serial` 與 `Serial1` 之間的所有資料透過 `while` 迴圈直接透傳轉發，並於 Wokwi 中將 TX1 腳位 18 與 RX1 腳位 19 短接成 Loopback 迴路進行驗證。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Mega 2560 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| Arduino Mega 2560 | TX1 傳送端 | RX1 腳位 19 | 與 RX1 對接形成硬體 Loopback 迴路 |
| Arduino Mega 2560 | RX1 接收端 | TX1 腳位 18 | 接收由 TX1 送出的測試位元組 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 輸入與顯示"]
    end

    subgraph MEGA["Arduino Mega 2560 控制核心"]
        S0["Serial UART0，9600 bps"]
        PASS["while 迴圈透傳轉發"]
        TX1["TX1 腳位 18"]
        RX1["RX1 腳位 19"]
    end

    MON -->|輸入文字| S0
    S0 --> PASS
    PASS -->|Serial1.write| TX1
    TX1 -->|綠色 Loopback 跳線| RX1
    RX1 -->|Serial1.read| PASS
    PASS -->|Serial.write| S0
    S0 -->|回顯文字| MON
```

## 電路與韌體設計要點

1. **`while` 迴圈一次清空緩衝區**：相較於 `if` 每次 `loop()` 僅搬運 1 個位元組，使用 `while (Serial.available())` 可在單輪迴圈內把接收緩衝區內的連續資料完整透傳，減少交錯掉字。
2. **9600 bps 降低模擬時序壓力**：在 Wokwi 模擬環境同時驅動 `Serial` 與 `Serial1` 腳位跳線時，將兩組波特率統一設為 9600 bps 可確保穩定無漏字。
3. **Loopback 迴路驗證**：將 TX1 腳位 18 與 RX1 腳位 19 直接跳線短接，輸入文字若原樣回顯即代表雙向直通正常。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，於下方 Serial Monitor 輸入任意文字並按 Enter，若原封不動回顯，即代表 `Serial` 與 `Serial1` 透傳運作正常。
