# IfStatementConditional 條件判斷門檻控制 LED

## 簡介

對應 Arduino 官方內建範例 05.Control 之 IfStatementConditional，讀取類比腳位 A0 的可變電阻數值，當讀值大於門檻值 `400` 時點亮數位第 13 腳 LED，否則熄滅，並於 Serial Monitor 即時印出數值。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 紅色發光二極體 | 陽極 | 數位第 13 腳 | 超過門檻時點亮 |
| 紅色發光二極體 | 陰極 | 限流電阻 R1 第一端 | 串聯 220 歐姆限流電阻 |
| 可變電阻 | VCC / GND / SIG | 5V / GND / A0 | 輸出 0 至 5 V 連續電壓 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

## 設計要點

1. **單一門檻二分判斷**：透過 `if (analogValue > threshold)` 將連續類比訊號轉為數位開關控制。
2. **序列埠即時監看**：每 100 毫秒印出一次 `analogValue`，方便核對切換臨界點。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可執行。
