# MultiSerial 多組硬體 UART 雙向轉發

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 MultiSerialMega，使用具備多組硬體 UART 的 Arduino Mega 2560，將 `Serial` 與 `Serial1` 之間收到的資料雙向轉發，並於 Wokwi 中將 TX1 腳位 18 與 RX1 腳位 19 短接成 Loopback 迴路進行驗證。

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
        S0["Serial UART0 連接電腦"]
        BRIDGE["loop 雙向轉發位元組"]
        TX1["TX1 腳位 18"]
        RX1["RX1 腳位 19"]
    end

    MON -->|輸入文字| S0
    S0 --> BRIDGE
    BRIDGE -->|Serial1.write| TX1
    TX1 -->|綠色 Loopback 跳線| RX1
    RX1 -->|Serial1.read| BRIDGE
    BRIDGE -->|Serial.write| S0
    S0 -->|回顯文字| MON
```

## 電路與韌體設計要點

1. **多組硬體 UART 架構**：Arduino Mega 2560 內建 `Serial`、`Serial1`、`Serial2`、`Serial3` 四組獨立硬體 UART，可將 `Serial` 保留給電腦除錯，同時以 `Serial1` 連接 GPS、藍牙或另一顆微控制器。
2. **Loopback 硬體自測**：因模擬環境無外接第二台序列裝置，將 TX1 腳位 18 與 RX1 腳位 19 直接跳線短接，從 Serial Monitor 輸入的每個位元組皆會經過硬體 UART1 送出並即時讀回。
3. **非阻塞雙向轉發**：分別以 `if (Serial1.available())` 與 `if (Serial.available())` 檢查兩組接收緩衝區，有資料即逐位元組轉送，避免任一端停等阻塞另一端。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，於下方 Serial Monitor 輸入任意文字並按 Enter，若原封不動回顯，即代表 `Serial` 與 `Serial1` 雙向轉發運作正常。
