# ReadASCIIString 序列埠解析 RGB 混色控制

## 簡介

對應 Arduino 官方內建範例 04.Communication 之 ReadASCIIString，透過 UART 序列埠接收三個以分隔字元隔開的 `0` 至 `255` 整數字串，經連續三次 `Serial.parseInt()` 解析並於換行符 `\n` 結尾確認後，以 `analogWrite()` 驅動數位第 3、5、6 腳控制共陰極 RGB LED 混色，同時回傳十六進位色碼。

## 硬體接線表

| 元件名稱 | 元件腳位 | Arduino Uno 腳位 | 電氣特性說明 |
| :--- | :--- | :--- | :--- |
| 共陰極 RGB LED | COM 陰極 | GND 接地端 1 | 系統共用參考地線 |
| 共陰極 RGB LED | R 紅色陽極 | 限流電阻 R1 第一端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R1 | 第二端 | 數位第 3 腳 | PWM 控制紅色亮度 |
| 共陰極 RGB LED | G 綠色陽極 | 限流電阻 R2 第一端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R2 | 第二端 | 數位第 5 腳 | PWM 控制綠色亮度 |
| 共陰極 RGB LED | B 藍色陽極 | 限流電阻 R3 第一端 | 串聯 220 歐姆限流電阻 |
| 限流電阻 R3 | 第二端 | 數位第 6 腳 | PWM 控制藍色亮度 |

## 電路佈局圖

![Wokwi 電路佈局圖](./diagram.png)

### 訊號流向圖

```mermaid
flowchart LR
    subgraph HOST["電腦端監控介面"]
        MON["Serial Monitor 輸入 R,G,B"]
    end

    subgraph MCU["Arduino Uno 控制核心"]
        PARSE["連續三次 Serial.parseInt 解析整數"]
        EOL["Serial.read 檢查結尾換行符"]
        PWM["constrain 鉗位與 analogWrite 輸出"]
        UART["回傳十六進位色碼"]
    end

    subgraph OUTPUT["共陰極 RGB LED 迴路"]
        RGB["RGB LED"]
        RES["220 歐姆限流電阻 R1 至 R3"]
        GND["GND 接地端 1"]
    end

    MON -->|UART RX| PARSE
    PARSE --> EOL
    EOL --> PWM
    EOL --> UART
    UART -->|UART TX| MON
    PWM --> RES
    RES --> RGB
    RGB --> GND
```

## 電路與韌體設計要點

1. **`Serial.parseInt()` 自動跳過分隔字元**：`parseInt()` 會自動略過開頭所有非數字且非負號的字元，碰到第一個數字開始組裝整數，再碰到任何非數字字元即停止回傳並將該字元留在緩衝區，因此逗號、空白或分號都能正常分隔數值。
2. **以換行符 `\n` 作為封包結尾**：第三次 `parseInt()` 停在結尾換行符上，隨後由 `if (Serial.read() == '\n')` 取出確認封包完整後才更新 LED 亮度。
3. **鉗位與十六進位回報**：使用 `constrain(..., 0, 255)` 防止超界數值，並透過 `Serial.print(..., HEX)` 回印當前 RGB 十六進位色碼。
4. **限流保護設計**：三色陽極皆獨立串聯 220 歐姆電阻限流，確保各 PWM 腳位工作在安全電流範圍內。

## 模擬方式

* 複製本目錄之 `sketch.ino` 與 `diagram.json` 內容至 Wokwi 線上編輯器即可直接執行模擬。
* 啟動模擬後，於下方 Serial Monitor 輸入 `255,100,0` 或 `0 255 128` 按 Enter，RGB LED 會即時切換顏色並回傳十六進位數值。
