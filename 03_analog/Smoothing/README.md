# Smoothing 環形緩衝區移動平均濾波

## 簡介

對應 Arduino 官方內建範例 03.Analog 之 Smoothing，透過類比腳位 A0 讀取可變電阻數值，並使用長度為 10 的環形緩衝區陣列搭配增量更新總和 `total`，以 $O(1)$ 時間複雜度計算移動平均值並透過 115200 波特率輸出至序列埠。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 可變電阻 | VCC | 5V 電源正極 | 供應分壓電位基準 |
| 可變電阻 | GND | GND 接地端 1 | 系統共用參考地線 |
| 可變電阻 | SIG | 類比腳位 A0 | 輸出 0 至 5 V 連續類比電壓 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph INPUT["可變電阻分壓迴路"]
        VCC["5V 電源正極"]
        POT["可變電阻"]
        GND_POT["GND 接地端 1"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        A0["類比腳位 A0 取樣"]
        RING["環形緩衝區扣除舊值並加入新值"]
        AVG["計算移動平均值 average"]
        UART["序列埠 115200 輸出"]
    end

    VCC -->|紅色電源線| POT
    POT -->|黑色接地線| GND_POT
    POT -->|SIG 類比訊號| A0
    A0 --> RING
    RING --> AVG
    AVG --> UART
```

## 電路與韌體設計要點

1. **環形緩衝區增量更新**：每次取樣前先從 `total` 減去即將被覆寫的舊讀值 `readings[index]`，寫入新讀值後再加回 `total`，無須每次重新走訪整個陣列加總。
2. **固定視窗平滑濾波**：當索引 `index` 達到 `NUMS` 10 時歸零回繞，形成固定長度的滑動視窗，有效抑制類比訊號的高頻跳動雜訊。
3. **浮點數平均輸出**：將 `total` 強制轉型為 `float` 後除以 `NUMS`，保留小數點後的平滑變化並印出至序列埠。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 旋轉畫面中的可變電阻旋鈕，Serial Monitor 會即時顯示經過 10 筆移動平均濾波後的平滑數值。
