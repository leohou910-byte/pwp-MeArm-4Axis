# MeArm 四軸連桿手臂

## 摘要

以 MeArm 四連桿機構為基礎，結合 Arduino UNO R3 開發板、四顆伺服馬達與雙軸搖桿，並以 PLA 材質 3D 列印製作機構零件，完成一台可透過搖桿控制的四軸機械手臂。製作中，嘗試以工程設計流程進行機構組裝、電路接線與程式撰寫，透過模組化角度控制函式、死區過濾、安全角度限制與序列埠狀態輸出除錯。在過程中，排除關節螺絲過緊造成的卡頓等問題。測試後，各軸都可以正常操作與抓放，後續希望能進一步優化操作手感、編寫多種預設運動抓取動作以及更多元操作互動的方式。

<img src="images/operation/20261124_094605.jpg" alt="MeArm 四軸連桿手臂" width="500">

## 一、 專題動機與目標

### 背景與動機

MeArm 可結合 Arduino 與搖桿控制，並透過成本較低的 3D 列印製作各機構零件，適合高中生實作。透過操作 3D 建模軟體、3D 列印機與編寫 Arduino 程式，不僅能練習與組員溝通合作，也能嘗試以工程設計流程（EDP）主導設計與組裝過程。

### 專題目標

- 繪製並列印整體機構零件
- 組裝伺服馬達、連桿與夾爪等機構
- 確認各部件（搖桿、伺服馬達）接腳與供電配置
- 設計可順暢運行的操作程式碼
- 驗證整體運作流程並進行優化

## 二、 機構設計與元件分配

### 3D 列印部件

<p>
    <img src="images/parts/20261006_090949.jpg" alt="3D 部件前視圖" height="400"/>
    <img src = "images/parts/20261006_090924.jpg" alt="3D 部件上視圖" height="400"/>
</p>

### 四連桿原理

四連桿機構只需搭配少量 3D 列印零件與伺服馬達，就能有靈活的活動範圍與夾取功能。透過平行四邊形連桿結構，手臂在擺動時能維持較穩定的姿態，並簡化各關節間的運動控制邏輯。

<img src="images/linkage_4-axis_motion_simulation.png" alt="以 Linkage 模擬四軸運動" width="800">

#### 轉軸功能分配

- **基座**：負責整組手臂的水平旋轉
- **大臂**：控制手臂前後伸展與主要高度變化
- **小臂**：搭配大臂連動，微調末端夾爪的上下位置
- **夾爪**：控制開合，完成物品的抓取與放置

### 元件清單與規格

| 元件 | 零件規格 |
| :--- | :--- |
| 主控板 | Arduino UNO R3 |
| 伺服馬達（4 顆） | SG90 × 3、MG996（底座）× 1 |
| 雙軸搖桿模組 | 類比雙軸搖桿模組 |
| 機械手臂骨架 | PLA 材質 3D 列印 |
| 電源供應 | 5V / 2A 外部電源 |
| 連接線材與螺絲 | 杜邦線、M3 螺絲 |

## 三、 機構、電路與程式實作

### 機構製作與組裝

參考 MeArm 開源機構設計，利用 3D 建模軟體調整零件尺寸與孔位後，以 PLA 材質 3D 列印製作骨架與連桿零件，再搭配螺絲與伺服馬達進行組裝。組裝時需注意各關節活動是否順暢、避免馬達燒毀，並將伺服馬達校正至初始角度（90°）後再固定手臂位置。

### 電路接線與供電

系統以 Arduino UNO R3 為主控板，搭配四顆伺服馬達與雙軸搖桿輸入控制。伺服馬達訊號線分別接至數位 PWM 腳位（D6、D7、D5、D9），搖桿類比輸出接至類比腳位（A0～A3），並使用外部 5V / 2A 電源提供伺服馬達所需電力。

#### Wokwi 模擬配線圖

<img src="images/wokwi_me-arm.png" alt="Wokwi 模擬電路配置" width="600">

### 程式邏輯與程式碼

MeArm 程式使用 `<Servo.h>` 控制四顆伺服馬達，初始化時將各關節角度設為 `90°` 並依照設定的死區（中間值 `512`、死區 `±100`）過濾搖桿微幅晃動。主迴圈每隔 `20 ms` 讀取 `A0～A3` 類比數值，透過 `servoo()` 函式依搖桿偏離方向每次增減 `2°`，並設定 `reverse` 提供反向設置，最終以 `range_min`、`range_max` 限制各軸安全轉動範圍，同時透過序列埠輸出目前四顆馬達角度方便除錯。

[Arduino 程式碼](firmware/test/test01.ino)

```c++
#include <Servo.h>
Servo myservo1, myservo2, myservo3, myservo4;

const int VR_PIN1 = A0;
const int VR_PIN2 = A1;
const int VR_PIN3 = A2;
const int VR_PIN4 = A3;
const int JOY_CENTER = 512;
const int JOY_DEADZONE = 100;

int val1, val2, val3, val4;
int ang1, ang2, ang3, ang4;
int joystick_ang_min, joystick_ang_max;

void initVar() {
    val1 = 90;
    val2 = 90;
    val3 = 90;
    val4 = 90;

    ang1 = JOY_CENTER;
    ang2 = JOY_CENTER;
    ang3 = JOY_CENTER;
    ang4 = JOY_CENTER;

    joystick_ang_min = JOY_CENTER - JOY_DEADZONE;
    joystick_ang_max = JOY_CENTER + JOY_DEADZONE;
}

void resetArm() {
    myservo1.attach(6);
    myservo2.attach(7);
    myservo3.attach(5);
    myservo4.attach(9);

    myservo1.write(val1);
    myservo2.write(val2);
    myservo3.write(val3);
    myservo4.write(val4);
}

void log() {
    Serial.print("M1:");
    Serial.print(val1);
    Serial.print("  M2:");
    Serial.print(val2);
    Serial.print("  M3:");
    Serial.print(val3);
    Serial.print("  M4:");
    Serial.println(val4);
}

void setup() {
    Serial.begin(9600);
    initVar();
    resetArm();
}

void servoo(Servo &servo, int &val, int ang, int range_min, int range_max, bool reverse = false) {
    int step = reverse ? -2 : 2;

    if (ang < joystick_ang_min) {
        val += step;
    } else if (ang > joystick_ang_max) {
        val -= step;
    }

    if (val < range_min) val = range_min;
    if (val > range_max) val = range_max;

    servo.write(val);
}

void loop() {
    ang1 = analogRead(VR_PIN1);
    ang2 = analogRead(VR_PIN2);
    ang3 = analogRead(VR_PIN3);
    ang4 = analogRead(VR_PIN4);

    servoo(myservo1, val1, ang1, 44, 165, true);
    servoo(myservo2, val2, ang2, 30, 165, true);
    servoo(myservo3, val3, ang3, 20, 165, false);
    servoo(myservo4, val4, ang4, 75, 145, false);

    log();
    
    delay(20);
}
```

## 四、 測試結果與問題排除

### 功能測試與結果

完成四軸手臂的組裝與程式編寫後，進行各軸的搖桿操控測試、活動範圍和抓放物品測試。最終，四顆伺服馬達都可以透過搖桿進行控制，各軸的角度也能限制在預設的安全範圍以內，並透過序列埠輸出監控目前角度狀態。實際操作過程中，機構組裝鬆緊度與搖桿的控制方向及抓放需微調才能正確運作。

### 遇到的問題與解決方案

#### 1. 連桿關節螺絲鎖太緊導致卡頓
- **問題情況**：部分連桿或關節處在轉動時容易卡住。
- **解決方案**：檢查發現關節連接處螺絲太緊，適度轉鬆螺絲，降低阻力，讓連桿能順利轉動。

#### 2. 搖桿控制判斷邏輯重複且不易調整
- **問題現象**：早期程式將四顆馬達的角度上下限以及增減條件分散寫在多個 `if` 中，調整參數時容易缺改或出錯，且搖桿中間區域及門檻固定不易統一調整。
- **解決方案**：將馬達角度更新邏輯整合成 `servoo()` 函式，以 `range_min`、`range_max` 與 `reverse` 參數統一控制範圍與轉向，並設定 `JOY_CENTER = 512` 與 `JOY_DEADZONE = 100` 作為中立死區，減少搖桿誤觸機率。

#### 3. 伺服馬達 `attach()` 放置位置與除錯不易
- **問題現象**：早期程式將 `attach()` 寫在 `loop()` 中，且角度的輸出監控資訊分散，修改時，程式可讀性較差。
- **解決方案**：將初始化與 `attach()` 整理至 `initVar()` 與 `resetArm()` 並於 `setup()` 執行一次，同時新增 `log()` 函式透過序列埠印出 `M1～M4` 角度，方便測試與除錯。

## 五、 專題檢討與未來展望

### 專題檢討

這次小組專題設計完成了四軸 MeArm 機構的 3D 列印與組裝、Arduino 伺服馬達控制程式編寫，以及雙軸搖桿操作與角度限制測試。過程中，了解到機構組裝鬆緊度會直接影響關節順暢度，需要多次練習抓到適當手感。在將控制邏輯模組化和加入序列埠輸出的調整中，學習到了如何將程式適當修改並使除錯更有效率。目前搖桿仍採逐格增減角度的方式操作，抓放與精準定位需靠操作者逐步微調，未來可能還能做一些調整來增進使用完整性。

### 未來展望

- **優化操作手感**：優化轉動步進方式、死區與各軸上下限，讓搖桿控制與抓放動作更平穩順暢。
- **擴充運動控制**：後續深入研究運動學計算或預設動作流程，讓手臂定位與重複執行更具便利性。
- **延伸控制方式**：加入序列埠指令操作或 AI 視覺辨識的控制模組，增加更多互動方式。
