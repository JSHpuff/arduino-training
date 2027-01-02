# WhileStatementConditional 按鍵觸發校正迴圈

## 簡介

對應 Arduino 官方內建範例 05.Control 之 WhileStatementConditional，按住數位第 2 腳按鍵期間透過 `while` 迴圈持續執行感測器極值校正並點亮第 13 腳指示燈；放開按鍵後，將 A0 讀值鉗位並映射為 PWM 控制第 9 腳 LED 亮度。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 黃色指示 LED | 陽極 | 數位第 13 腳 | 校正期間常亮提示 |
| 紅色 PWM LED | 陽極 | 數位第 9 腳 | 依校正範圍 PWM 調光 |
| 可變電阻 | VCC / GND / SIG | 5V / GND / A0 | 模擬待校正感測訊號 |
| 微動按鍵開關 | 接腳 2.l / 1.r | 數位第 2 腳 / GND | `INPUT_PULLUP` 按住進入校正 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

## 設計要點

1. **`while` 條件鎖定模式**：按住按鍵期間持續停留在 `while (digitalRead(buttonPin) == LOW)` 迴圈內執行 `calibrate()`，放開即自動退出回到正常調光輸出。
2. **正確初始化雙向極值**：將 `sensorMin` 初始化為 `1023`、`sensorMax` 初始化為 `0`，確保校正期間能正確捕捉環境的真實最小值與最大值。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可執行。
