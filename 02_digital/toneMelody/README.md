# toneMelody 按鍵觸發旋律播放

## 簡介

對應 Arduino 官方內建範例 02.Digital 之 toneMelody，透過數位第 7 腳啟用內部弱上拉電阻偵測按鍵觸發，並依 `NOTES[]` 音符陣列與 `NOTE_DURAS[]` 拍號陣列呼叫 `tone()` 驅動數位第 8 腳無源蜂鳴器播放完整旋律。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 無源蜂鳴器 | 正極 2 | 數位第 8 腳 | 輸出指定頻率方波訊號 |
| 無源蜂鳴器 | 負極 1 | 限流電阻 R1 第一端 | 串聯 10K 歐姆限流電阻 |
| 限流電阻 R1 | 第二端 | GND 接地端 1 | 系統共用參考地線 |
| 微動按鍵開關 | 接腳 2.l | 數位第 7 腳 | 啟用內部上拉輸入觸發端 |
| 微動按鍵開關 | 接腳 1.r | GND 接地端 3 | 按下時導通至參考地 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph INPUT["按鍵觸發迴路"]
        BTN["綠色微動按鍵開關"]
        GND_BTN["GND 接地端 3"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        PIN7["數位第 7 腳，內部上拉"]
        MELODY["呼叫 melody 依序讀取音符與拍號"]
        TONE["tone 與 delay 1.3 倍間隔控制"]
        PIN8["數位第 8 腳輸出"]
    end

    subgraph OUTPUT["蜂鳴器發聲迴路"]
        BUZ["無源蜂鳴器"]
        R1["10K 歐姆限流電阻 R1"]
        GND_BUZ["GND 接地端 1"]
    end

    GND_BTN --> BTN
    BTN -->|LOW 觸發| PIN7
    PIN7 --> MELODY
    MELODY --> TONE
    TONE --> PIN8
    PIN8 -->|綠色訊號線| BUZ
    BUZ --> R1
    R1 --> GND_BUZ
```

## 電路與韌體設計要點

1. **按鍵觸發啟動旋律**：數位第 7 腳配置 `INPUT_PULLUP`，主迴圈持續檢查接腳是否為 `LOW`，按下按鍵即呼叫 `melody()` 函式播放一次完整樂句。
2. **雙陣列綁定音高與節拍**：`NOTES[]` 儲存音符頻率巨集，`NOTE_DURAS[]` 儲存對應音符分母拍數，透過 `1000 / NOTE_DURAS[i]` 換算為實際發聲毫秒數。
3. **1.3 倍音符間隔**：每個音符發聲後搭配 `delay(note_dura * 1.30)` 並接續 `noTone(BUZ)`，保留 30% 靜音間隙讓相鄰同音符清晰斷開。
4. **限流電阻保護**：無源蜂鳴器負極串聯 10K 歐姆電阻 R1 接地，將單腳輸出電流限制在 0.5 mA 以內，保護微控制器接腳並維持適中音量。

## 模擬方式

* 複製本目錄之 `sketch.ino`、`diagram.json` 與 `libraries.txt` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 點擊畫面中的綠色微動按鍵，無源蜂鳴器即會依序播放 8 個音符組成的旋律，播放完畢後自動停止等待下一次按壓。
