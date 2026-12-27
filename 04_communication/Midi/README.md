# Midi 封包格式與半音階蜂鳴器模擬

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 Midi，由於 Wokwi 模擬環境無內建 MIDI 插座與音源合成器，本版本保留 `0x1E` 至 `0x59` 的 `noteOn(cmd, pitch, velocity)` 3-byte 封包結構，改於 Serial Monitor 以 115200 波特率印出十六進位封包內容，並透過標準音高公式換算頻率驅動數位第 8 腳無源蜂鳴器發聲。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 無源蜂鳴器 | 正極 2 | 數位第 8 腳 | 輸出換算後的方波頻率 |
| 無源蜂鳴器 | 負極 1 | 限流電阻 R1 第一端 | 串聯 10K 歐姆限流電阻 |
| 限流電阻 R1 | 第二端 | GND 接地端 1 | 系統共用參考地線 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph MCU["Arduino Uno 控制核心"]
        LOOP["note 由 0x1E 遞增至 0x59"]
        PKT["noteOn 組成 cmd、pitch、velocity"]
        UART["Serial.print 輸出十六進位封包"]
        CALC["音高公式換算頻率並呼叫 tone"]
        PIN8["數位第 8 腳輸出"]
    end

    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 顯示 3-byte 封包"]
    end

    subgraph OUTPUT["蜂鳴器發聲迴路"]
        BUZ["無源蜂鳴器"]
        R1["10K 歐姆限流電阻 R1"]
        GND["GND 接地端 1"]
    end

    LOOP --> PKT
    PKT --> UART
    UART --> MON
    PKT --> CALC
    CALC --> PIN8
    PIN8 --> BUZ
    BUZ --> R1
    R1 --> GND
```

## 電路與韌體設計要點

1. **MIDI 3-byte Note On 封包**：每組訊息由指令位元組 `0x90`、音高編號 `pitch` 與力道 `velocity` 組成；當 `velocity` 為 `0` 時代表 Note Off 停止發聲。
2. **半音階循環播放**：主迴圈讓 `note` 從 `0x1E` 對應 `F#-0` 遞增至 `0x59` 對應 `F#-5`，共 60 個半音，每音發聲 100 毫秒後靜音 100 毫秒。
3. **MIDI 編號轉頻率**：透過標準十二平均律公式 `440.0 * pow(2.0, (pitch - 69) / 12.0)` 將音高編號換算為實際頻率交由 `tone()` 輸出。
4. **限流保護設計**：無源蜂鳴器負極串聯 10K 歐姆電阻 R1 接地，將單腳輸出電流限制在 0.5 mA 以內並維持適中音量。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後 Serial Monitor 會自動開啟並持續印出 `0x90 0x1E 0x45` 等 3-byte 封包，同時無源蜂鳴器會依序發出由低至高的半音階。
