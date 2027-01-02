# PhysicalPixel 序列埠字元指令控制 LED

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 PhysicalPixel，透過 UART 序列埠以 115200 波特率監聽電腦端輸入的單一字元指令，收到 `'H'` 時點亮數位第 13 腳紅色發光二極體並回報 `LED ON`，收到 `'L'` 時熄滅並回報 `LED OFF`。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 紅色發光二極體 | 陽極 | 數位第 13 腳 | 輸出高電位時導通點亮 |
| 紅色發光二極體 | 陰極 | 限流電阻 R1 第一端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R1 | 第二端 | GND 接地端 1 | 系統共用參考地線 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 輸入 H 或 L"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        AVAIL["檢查 Serial.available 大於 0"]
        READ["Serial.read 讀取單一字元"]
        CMD["比對 H 點亮 / L 熄滅並回傳狀態"]
        PIN13["數位第 13 腳輸出"]
    end

    subgraph OUTPUT["LED 負載迴路"]
        LED["紅色發光二極體"]
        R1["220 歐姆限流電阻 R1"]
        GND["GND 接地端 1"]
    end

    MON -->|UART RX| AVAIL
    AVAIL --> READ
    READ --> CMD
    CMD -->|UART TX 回報| MON
    CMD --> PIN13
    PIN13 -->|綠色訊號線| LED
    LED --> R1
    R1 --> GND
```

## 電路與韌體設計要點

1. **先確認緩衝區有資料**：每次迴圈先判斷 `if (Serial.available() > 0)` 確認 UART 接收緩衝區內至少有 1 個位元組才呼叫 `Serial.read()`，避免緩衝區為空時重複讀回無效值 `-1`。
2. **單一字元指令觸發**：直接比對 `'H'` 對應 ASCII 72 與 `'L'` 對應 ASCII 76，其餘字元包含尾端換行符 `\r` 與 `\n` 皆會自動忽略，不影響當前 LED 狀態。
3. **雙向狀態回報**：切換 LED 同時透過 `Serial.println()` 回傳 `LED ON` 或 `LED OFF`，方便確認指令已被正確接收執行。
4. **限流保護設計**：發光二極體陰極串聯 220 歐姆電阻 R1 連接至接地端，將順向電流限制在約 13.6 mA 安全範圍內。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，於下方 Serial Monitor 輸入 `H` 按 Enter 點亮紅色發光二極體，輸入 `L` 按 Enter 熄滅紅色發光二極體。
