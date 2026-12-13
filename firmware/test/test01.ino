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

    servoo(myservo1, val1, ang1, 44, 165, false);
    servoo(myservo2, val2, ang2, 30, 165, false);
    servoo(myservo3, val3, ang3, 20, 165, false);
    servoo(myservo4, val4, ang4, 75, 145, false);

    log();
    
    delay(20);
}
