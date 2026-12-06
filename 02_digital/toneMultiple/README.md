# toneMultiple 多蜂鳴器分時切換發聲

## 簡介

對應 Arduino 官方內建範例 02.Digital 之 toneMultiple，透過數位第 9、10、11 腳分別連接三顆無源蜂鳴器，於主迴圈中以分時切換方式依序呼叫 `tone()` 與 `noTone()`，使三顆蜂鳴器輪流發出 440 Hz、494 Hz 與 523 Hz 音高。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 無源蜂鳴器 1 | 正極 2 | 數位第 11 腳 | 輸出方波訊號，發聲 300 毫秒 |
| 無源蜂鳴器 2 | 正極 2 | 數位第 10 腳 | 輸出方波訊號，發聲 500 毫秒 |
| 無源蜂鳴器 3 | 正極 2 | 數位第 9 腳 | 輸出方波訊號，發聲 200 毫秒 |
| 無源蜂鳴器 1 至 3 | 負極 1 | 限流電阻 R1 至 R3 第一端 | 各別串聯 10K 歐姆限流電阻 |
| 限流電阻 R1 至 R3 | 第二端 | GND 接地端 1 | 系統共用參考地線 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph MCU["Arduino Uno 控制核心"]
        ARRAY["BUZS、TONES、DURAS 三陣列查表"]
        TONE["分時呼叫 tone、delay、noTone"]
        PIN9["數位第 9 腳"]
        PIN10["數位第 10 腳"]
        PIN11["數位第 11 腳"]
    end

    subgraph OUTPUT["三組蜂鳴器負載迴路"]
        BZ3["蜂鳴器 3，440 Hz"]
        BZ2["蜂鳴器 2，494 Hz"]
        BZ1["蜂鳴器 1，523 Hz"]
        RES["10K 歐姆限流電阻 R1 至 R3"]
        GND["GND 接地端 1"]
    end

    ARRAY --> TONE
    TONE --> PIN9
    TONE --> PIN10
    TONE --> PIN11
    PIN9 --> BZ3
    PIN10 --> BZ2
    PIN11 --> BZ1
    BZ3 --> RES
    BZ2 --> RES
    BZ1 --> RES
    RES --> GND
```

## 電路與韌體設計要點

1. **三組平行陣列查表**：將腳位 `BUZS[]`、頻率 `TONES[]` 與時長 `DURAS[]` 分別存放於三個長度相同的陣列，透過 `for` 迴圈以同一索引依序驅動三顆蜂鳴器。
2. **分時切換單一 Timer2**：由於 Arduino 內建 `tone()` 僅使用單一硬體定時器 Timer2，同一時間只能驅動一顆蜂鳴器發聲。程式在每顆蜂鳴器發聲並 `delay(DURAS[i])` 結束後立即呼叫 `noTone(BUZS[i])` 釋放資源，再切換至下一顆蜂鳴器。
3. **無需手動 pinMode**：`tone()` 函式內部會自動將目標接腳配置為 `OUTPUT` 模式，因此 `setup()` 內無需額外呼叫 `pinMode()`。
4. **限流電阻保護**：三顆無源蜂鳴器負極皆串聯 10K 歐姆電阻接地，將單腳輸出電流限制在 0.5 mA 以內，避免接腳過載並維持適中音量。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，三顆無源蜂鳴器會依序輪流發出 440 Hz 持續 200 毫秒、494 Hz 持續 500 毫秒、523 Hz 持續 300 毫秒的音階，並循環重複播放。
