# SerialCallResponseASCII 序列埠握手與 ASCII 回傳

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 SerialCallResponseASCII，開機後透過 `establishContact()` 每 300 毫秒送出 `"0,0,0"` 等待電腦端握手；連線建立後，每當收到電腦端傳來的任意位元組，即讀取兩組類比腳位 A0、A1 並以 `map()` 映射至 0 至 255，搭配數位第 2 腳按鍵狀態，以逗號分隔的 ASCII 純文字格式回傳。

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
        HS["establishContact 每 300 ms 送出 0,0,0"]
        WAIT["等待 Serial.available 大於 0"]
        READ["讀取 A0、A1 與 D2 並以 map 縮放"]
        TX["以逗號分隔 ASCII 文字回傳"]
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

1. **逗號分隔 ASCII 輸出**：透過 `Serial.print()` 與逗號分隔並以 `Serial.println()` 換行結尾，輸出如 `128,64,255` 的純文字封包，可直接於 Serial Monitor 閱讀或交由 Python、Processing 以逗號切分。
2. **握手訊息改用 `"0,0,0"`**：`establishContact()` 送出與正式資料格式一致的三欄位字串，讓主機端從第一筆封包起就維持統一解析規則。
3. **ADC 切換穩定延遲**：在讀取 `analogRead(A0)` 與 `analogRead(A1)` 之間插入 `delay(10)`，降低類比多工器切換時的相鄰通道殘留電位干擾。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後 Serial Monitor 會持續印出 `0,0,0`；輸入任意字元按 Enter 即可完成握手，之後每輸入一次任意字元便會回報目前的 `A0,A1,BTN` 逗號分隔數值。
