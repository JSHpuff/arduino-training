# ASCIITable 序列埠 ASCII 編碼表輸出

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 ASCIITable，無須外接任何電子元件，直接透過 UART 序列埠以 115200 波特率依序輸出 ASCII 編碼 33 至 126 的可顯示字元，以及對應的十進位、十六進位、八進位與二進位數值表示。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| Arduino Uno 開發板 | USB / UART 介面 | TX 腳位 1 / RX 腳位 0 | 透過板載 USB 轉序列晶片連接電腦 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph MCU["Arduino Uno 控制核心"]
        INIT["Serial.begin 115200 初始化"]
        LOOP["showing 由 33 遞增至 126"]
        FMT["Serial.write 輸出字元與各進位格式化"]
        STOP["達到 126 後進入無窮迴圈停止"]
    end

    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 顯示編碼表"]
    end

    INIT --> LOOP
    LOOP --> FMT
    FMT -->|UART TX| MON
    FMT --> STOP
```

## 電路與韌體設計要點

1. **`Serial.write()` 與 `Serial.print()` 差異**：`Serial.write(showing)` 直接傳送原始位元組，終端機會依 ASCII 編碼將其顯示為對應字元如 `!`、`A`、`~`；`Serial.print(showing)` 則將數值轉成十進位文字字串後傳送。
2. **多進位格式化輸出**：搭配 `HEX`、`OCT`、`BIN` 格式參數，可同步印出同一個位元組在十六進位、八進位與二進位下的表示方式。
3. **單次輸出停止機制**：當 `showing` 累加至 `126` 對應字元 `~` 後，程式進入 `while (true)` 無窮迴圈停駐，避免編碼表無限重複洗頻。
4. **`while (!Serial)` 等待邏輯**：主要用於具備原生 USB 介面的開發板，確保序列埠開啟後才開始輸出；在 Arduino Uno 上該條件會立即成立。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後開啟 Serial Monitor，即可看到編號 33 至 126 的完整 ASCII 字元與各進位對照表。
