# SerialEvent 序列埠事件回呼與字串接收

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 SerialEvent，無須外接任何電子元件，利用 Arduino 核心在每次 `loop()` 結束後自動觸發的 `serialEvent()` 回呼函式，逐字元累積接收輸入字串並於收到換行符 `\n` 時將完整字串回印至序列埠。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| Arduino Uno 開發板 | USB / UART 介面 | TX 腳位 1 / RX 腳位 0 | 透過板載 USB 轉序列晶片連接電腦 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 輸入一整行文字"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        EVT["loop 結束自動觸發 serialEvent"]
        BUF["逐字元附加至 inputString"]
        FLAG["收到換行符設 stringComplete = true"]
        LOOP["loop 印出 Received 並清空緩衝"]
    end

    MON -->|UART RX| EVT
    EVT --> BUF
    BUF --> FLAG
    FLAG --> LOOP
    LOOP -->|UART TX| MON
```

## 電路與韌體設計要點

1. **`inputString.reserve(200)` 預先配置空間**：在 `setup()` 中一次向 Heap 保留 200 Bytes 連續空間，避免 `inputString += inChar` 逐字附加時反覆重新配置與搬移記憶體，降低 2 KB SRAM 環境的碎片化風險。
2. **`serialEvent()` 並非硬體中斷**：Arduino 的 `main()` 僅在每次 `loop()` 執行結束後檢查 `Serial.available()`，有資料才呼叫 `serialEvent()`。若 `loop()` 內存在 `delay()`，事件一樣會被延後執行。
3. **過濾 `\r` 僅以 `\n` 判定結尾**：兼容 LF 與 CRLF 兩種終端機換行設定，確保回印字串不會夾帶多餘的歸位字元。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，於下方 Serial Monitor 輸入一整行文字並按 Enter，即可看到 `Received: ` 加上完整輸入字串。
