# switchCase 類比區間多段分類

## 簡介

對應 Arduino 官方內建範例 05.Control 之 switchCase，讀取類比腳位 A0 的可變電阻數值並以 `map()` 映射至 `0` 至 `3` 四個離散區間，透過 `switch-case` 在 Serial Monitor 輸出對應等級字串 `dark`、`dim`、`medium`、`bright`。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 可變電阻 | VCC / GND / SIG | 5V / GND / A0 | 輸出 0 至 5 V 連續電壓 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

## 設計要點

1. **連續轉離散區間**：透過 `map(sensorReading, 0, 1023, 0, 3)` 將 1024 階類比讀值劃分為 4 個區間，符合 `switch` 僅支援整數與字元常數的語法限制。
2. **`break` 防止穿透**：每個 `case` 結尾皆加上 `break`，避免執行流繼續掉入下一個分支。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可執行。
