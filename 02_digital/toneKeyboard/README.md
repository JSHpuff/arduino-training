# toneKeyboard 多按鍵音階電子琴

## 簡介

對應 Arduino 官方內建範例 02.Digital 之 toneKeyboard，透過數位第 2、3、4 腳啟用內部弱上拉電阻讀取三顆微動按鍵開關狀態，並依對應音符頻率表以 `tone()` 驅動數位第 8 腳無源蜂鳴器發聲。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 無源蜂鳴器 | 正極 2 | 限流電阻 R1 第一端 | 串聯 10K 歐姆限流電阻 |
| 限流電阻 R1 | 第二端 | 數位第 8 腳 | 輸出指定頻率方波訊號 |
| 無源蜂鳴器 | 負極 1 | GND 接地端 1 | 系統共用參考地線 |
| 微動按鍵 1 | 接腳 2.l | 數位第 2 腳 | 啟用內部上拉輸入，對應 Do 音符 |
| 微動按鍵 2 | 接腳 2.l | 數位第 3 腳 | 啟用內部上拉輸入，對應 Re 音符 |
| 微動按鍵 3 | 接腳 2.l | 數位第 4 腳 | 啟用內部上拉輸入，對應 Mi 音符 |
| 微動按鍵 1 至 3 | 接腳 1.r | GND 接地端 3 | 按下時導通至參考地 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph INPUT["三鍵輸入迴路"]
        BTN1["按鍵 1，對應 Do"]
        BTN2["按鍵 2，對應 Re"]
        BTN3["按鍵 3，對應 Mi"]
        GND_BTN["GND 接地端 3"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        PINS["數位第 2 至 4 腳，內部上拉"]
        SCAN["迴圈掃描 BTNS 與 NOTES 查表"]
        TONE["tone 與 noTone 方波控制"]
        PIN8["數位第 8 腳輸出"]
    end

    subgraph OUTPUT["蜂鳴器發聲迴路"]
        R1["10K 歐姆限流電阻 R1"]
        BUZ["無源蜂鳴器"]
        GND_BUZ["GND 接地端 1"]
    end

    GND_BTN --> BTN1
    GND_BTN --> BTN2
    GND_BTN --> BTN3
    BTN1 -->|LOW 觸發| PINS
    BTN2 -->|LOW 觸發| PINS
    BTN3 -->|LOW 觸發| PINS
    PINS --> SCAN
    SCAN --> TONE
    TONE --> PIN8
    PIN8 --> R1
    R1 --> BUZ
    BUZ --> GND_BUZ
```

## 電路與韌體設計要點

1. **平行陣列查表架構**：將腳位編號存入 `BTNS[]`、對應音高巨集存入 `NOTES[]`，透過 `sizeof(BTNS) / sizeof(BTNS[0])` 自動計算按鍵數量，日後擴充按鍵只需同步增補陣列項目。
2. **內部上拉負邏輯掃描**：三顆按鍵統一配置 `INPUT_PULLUP`，未按壓時維持 `HIGH`，按下導通接地變為 `LOW`。主迴圈以 `for` 迴圈依序掃描，偵測到 `LOW` 即記錄對應音高並 `break` 跳出。
3. **單音優先與靜音切換**：若掃描結束 `activate_key != -1`，呼叫 `tone(BUZ, activate_key)` 持續輸出該頻率方波；若無任何按鍵被按下，則呼叫 `noTone(BUZ)` 停止輸出並關閉硬體定時器。
4. **限流電阻保護**：數位第 8 腳串聯 10K 歐姆電阻 R1 驅動蜂鳴器，將輸出電流限制在 0.5 mA 以內，降低音量並保護微控制器接腳。

## 模擬方式

* 複製本目錄之 `sketch.ino`、`diagram.json` 與 `libraries.txt` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 分別點擊畫面中的三顆綠色微動按鍵，無源蜂鳴器會依序發出 Do、Re、Mi 對應音高；放開按鍵後隨即靜音。
