# barGraph

對應 Arduino 官方內建範例 `07.Display -> barGraph`，使用類比輸入讀取可變電阻數值，透過 `map()` 線性映射為 0 至 10 級，依序點亮 10 段 LED 長條圖。

## 硬體接線

| 元件名稱 | 元件接腳 | Arduino Uno 腳位 | 說明 |
| :--- | :--- | :--- | :--- |
| 可變電阻 | VCC | 5V | 供應參考高電位 |
| 可變電阻 | GND | GND | 系統共用接地 |
| 可變電阻 | SIG | A0 | 輸出類比電壓訊號 |
| LED 長條圖 | A1 至 A10 | D2 至 D11 | 各段 LED 陽極控制 |
| LED 長條圖 | C1 至 C10 | GND | 各段陰極共用接地 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

## 設計要點

1. 將 10 個 LED 腳位收進 `ledPins[]` 陣列，於 `setup()` 與 `loop()` 內以迴圈批次設定方向與輸出電位。
2. 以 `map(sensorReading, 0, 1023, 0, ledCount)` 將 10 位元類比讀值換算為點亮段數 `ledLevel`。
3. 迴圈中以 `i < ledLevel` 決定點亮或熄滅，避免殘留前一次轉動時的亮燈狀態。
