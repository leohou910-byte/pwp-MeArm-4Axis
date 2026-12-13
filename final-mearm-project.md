# MeArm 四軸連桿手臂

## 摘要

...

## 一、 專題動機與目標

### 背景與動機

MeArm 可結合 Arduino 與搖桿控制，並透過成本較低的 3D 列印製作各機構零件，適合高中生實作。透過操作 3D 建模軟體、3D 列印機與編寫 Arduino 程式，不僅能練習與組員溝通協合作，也能嘗試以工程設計流程（EDP）主導設計與組裝過程。

### 專題目標

- 繪製並列印整體機構零件
- 組裝伺服馬達、連桿與夾爪等機構
- 確認各部件（搖桿、伺服馬達）接腳與供電配置
- 設計可順暢運行的操作程式碼
- 驗證整體運作流程並進行優化

## 二、 機構設計與元件分配

### 四連桿原理

<img src="images/linkage 4-axis motion simulation.png" width="500">

四連桿機構只需搭配少量 3D 列印零件與伺服馬達，就能有靈活的活動範圍與夾取功能。透過平行四邊形連桿結構，手臂在擺動時能維持較穩定的姿態，並簡化各關節間的運動控制邏輯。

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

<img src="images/wokwi me-arm.png" width="500">

### 程式邏輯與程式碼

MeArm 程式使用 `<Servo.h>` 控制四顆伺服馬達，初始化時將各關節角度設為 `90°` 並依設定死區（中間值 `512`、死區 `±100`）過濾搖桿微幅晃動。主迴圈每隔 `20 ms` 讀取 `A0～A3` 類比數值，透過 `servoo()` 函式依搖桿偏離方向每次增減 `2°`，並設定 `reverse` 提供反向設置，並以 `range_min`、`range_max` 限制各軸安全轉動範圍，同時透過序列埠輸出目前四顆馬達角度方便除錯。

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

...

## 五、 專題檢討與未來展望

...
