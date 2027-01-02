# SerialCallResponse 序列埠握手與問答回傳

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 SerialCallResponse，開機後透過 `establishContact()` 每 300 毫秒送出 `'A'` 等待電腦端握手；連線建立後，每當收到電腦端傳來的任意位元組，即讀取兩組類比腳位 A0、A1 並縮放至 0 至 255，搭配數位第 2 腳按鍵狀態一併回傳。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 可變電阻 1 | VCC / GND | 5V / GND 接地端 1 | 供應分壓電位基準 |
| 可變電阻 1 | SIG | 類比腳位 A0 | 讀取第一組感測數值 |
| 可變電阻 2 | VCC / GND | 5V / GND 接地端 1 | 供應分壓電位基準 |
| 可變電阻 2 | SIG | 類比腳位 A1 | 讀取第二組感測數值 |
| 微動按鍵開關 | 接腳 2.l | 數位第 2 腳 | 啟用內部上拉輸入偵測端 |
| 微動按鍵開關 | 接腳 1.r | GND 接地端 3 | 按下時導通至參考地 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph INPUT["感測器與按鍵輸入"]
        POT1["可變電阻 1，接 A0"]
        POT2["可變電阻 2，接 A1"]
        BTN["綠色微動按鍵，接 D2"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        HS["establishContact 每 300 ms 送出 A"]
        WAIT["等待 Serial.available 大於 0"]
        READ["讀取 A0、A1 除以 4 與 D2 按鍵"]
        TX["回傳 A0、A1、BTN 狀態"]
    end

    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 握手與顯示"]
    end

    HS -->|UART TX| MON
    MON -->|輸入任意字元| WAIT
    POT1 --> READ
    POT2 --> READ
    BTN --> READ
    WAIT --> READ
    READ --> TX
    TX -->|UART TX| MON
```

## 電路與韌體設計要點

1. **握手等待機制**：在 `setup()` 呼叫 `establishContact()`，於 `while (Serial.available() <= 0)` 期間每 300 毫秒發送一次 `A`，直到收到電腦端傳送任意位元組才正式進入 `loop()`。
2. **一問一答流量控制**：`loop()` 不主動狂印資料，而是每收到 1 個位元組才回覆 1 組感測器讀值，確保電腦端接收緩衝區不會爆滿。
3. **ADC 切換穩定延遲**：在讀取 `analogRead(A0)` 與 `analogRead(A1)` 之間插入 `delay(10)`，讓 ATmega328P 內部多工器切換類比通道後有足夠時間對取樣保持電容充放電，降低相鄰通道干擾。
4. **除以 4 縮放解析度**：利用整數除以 4 將 10 位元讀值 0 至 1023 縮放為 0 至 255，與 8 位元位元組範圍對齊。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後 Serial Monitor 會持續印出 `A`；輸入任意字元按 Enter 即可完成握手，之後每輸入一次任意字元便會回報目前的 `A0`、`A1` 與 `BTN` 狀態。
