#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// --- Pin Definitions: Sensors ---
#define SensorCheckTable_L PA2
#define SensorCheckTable_R PA3
#define SensorBSlidBreakDown PA0
#define SensorBSlidBreakUp PA1
#define SensorCheckBottle PB1
#define SensorCheckBox PB0

// --- Pin Definitions: Switches ---
#define SW1 PB3
#define SW2 PB4
#define SW3 PB5

// --- Pin Definitions: Motors ---
#define M1_PWM   PB6
#define M1_DIR   PB12
#define M2_PWM   PB7  
#define M2_DIR   PB13
#define M3_PWM   PB8 
#define M3_DIR   PB14

// --- Global Objects & Variables ---
HardwareTimer *tim4;

// I2C2 สำหรับ PCA9685 (SDA=PB11, SCL=PB10)
TwoWire myWire(PB11, PB10);
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40, myWire);

// --- Servo Configuration ---
// ค่า Pulse Width สำหรับ Servo ส่วนใหญ่จะอยู่ที่ประมาณ 150 (0 องศา) ถึง 600 (180 องศา) ที่ 50Hz
#define SERVOMIN  150 // ค่าต่ำสุด (0 องศา)
#define SERVOMAX  600 // ค่าสูงสุด (180 องศา)

#define Box_Down  1 
#define Box_Up    2
#define BucketBottle_Out 1 
#define BucketBottle_In  2
#define Bottle_Out 1 
#define Bottle_In  2

int SelectBoxUpDown = 0;
int SelectBucketBottleInOut = 0;
int SelectBottleInOut = 0;

bool enableSlidControl = false; 
bool enableBottleControl = false; 

// ตัวแปรสำหรับ PCA9685 Servo
int pcaChannel = 15;
int pcaAngle = 0; // รับค่าเป็น 0 - 180 องศา

// --- Function Prototypes ---
void setMotor(int p_pwm, int p_dir, float val);
bool ControlSlidBox_Updown(int pos);
void SetSlideBucketBottle(int pos);
void SetSlideBottle(int pos);
void handleRosInput();
void publishSensors();
int angleToTicks(int angle);

void setup() {
  //disableDebugPorts(); 
  Serial.begin(115200);

  // --- PCA9685 & I2C2 Setup ---
  myWire.begin();
  pca.begin();
  pca.setPWMFreq(50); // Servo ทำงานที่ 50Hz เท่านั้น

  // --- PWM Setup สำหรับมอเตอร์บนบอร์ด (20kHz) ---
  pinMode(M1_PWM, OUTPUT);
  tim4 = new HardwareTimer(TIM4); 
  tim4->setMode(2, TIMER_OUTPUT_COMPARE_PWM1, M2_PWM); 
  tim4->setMode(3, TIMER_OUTPUT_COMPARE_PWM1, M3_PWM);
  tim4->setOverflow(20000, HERTZ_FORMAT); 
  tim4->resume();

  pinMode(M1_DIR, OUTPUT);
  pinMode(M2_DIR, OUTPUT);
  pinMode(M3_DIR, OUTPUT);

  // --- Input Setup ---
  pinMode(SensorCheckTable_L, INPUT_PULLUP);
  pinMode(SensorCheckTable_R, INPUT_PULLUP);
  pinMode(SensorBSlidBreakDown, INPUT_PULLUP);
  pinMode(SensorBSlidBreakUp, INPUT_PULLUP);
  pinMode(SensorCheckBottle, INPUT_PULLUP);
  pinMode(SensorCheckBox, INPUT_PULLUP);
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);


  
  // Homing
  SelectBucketBottleInOut = BucketBottle_In;
  SetSlideBucketBottle(SelectBucketBottleInOut);
  enableSlidControl = true;
  while(!ControlSlidBox_Updown(Box_Down));
  enableSlidControl = false;


  pca.setPWM(0, 0, angleToTicks(90));
  pca.setPWM(1, 0, angleToTicks(90));
  pca.setPWM(2, 0, angleToTicks(100));
  pca.setPWM(3, 0, angleToTicks(90));
  pca.setPWM(4, 0, angleToTicks(90));
  pca.setPWM(5, 0, angleToTicks(90));
  pca.setPWM(6, 0, angleToTicks(90));
  pca.setPWM(7, 0, angleToTicks(90));
  pca.setPWM(8, 0, angleToTicks(90));
  pca.setPWM(9, 0, angleToTicks(90));
  pca.setPWM(10, 0, angleToTicks(90));
  pca.setPWM(11, 0, angleToTicks(90));
  pca.setPWM(12, 0, angleToTicks(90));
  pca.setPWM(13, 0, angleToTicks(90));
  pca.setPWM(14, 0, angleToTicks(90));
  pca.setPWM(15, 0, angleToTicks(90));
  
  Serial.println("System Ready with Servo Control (50Hz)");
}

void loop() {
  handleRosInput();    
  publishSensors();    

  SetSlideBucketBottle(SelectBucketBottleInOut);
  ControlSlidBox_Updown(SelectBoxUpDown);
  SetSlideBottle(SelectBottleInOut);

  // ส่งค่าไปยัง Servo (แปลงองศาเป็น Ticks)
  int ticks = angleToTicks(pcaAngle);
  pca.setPWM(pcaChannel, 0, ticks);

  delay(1);
}

// ฟังก์ชันแปลงมุม 0-180 เป็นค่า 0-4095 ticks
int angleToTicks(int angle) {
  if (angle < 0) angle = 0;
  if (angle > 180) angle = 180;
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

void handleRosInput() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'C') {
      if (Serial.read() == ',') {
        SelectBoxUpDown = Serial.parseInt();
        SelectBucketBottleInOut = Serial.parseInt();
        SelectBottleInOut = Serial.parseInt();
        enableSlidControl = Serial.parseInt();
        enableBottleControl = Serial.parseInt();
        pcaChannel = Serial.parseInt();
        pcaAngle = Serial.parseInt(); // รับค่าเป็น 0-180
      }
    }
  }
}

void publishSensors() {
  static unsigned long lastTime = 0;
  if (millis() - lastTime > 50) { 
    Serial.print("S,");
    Serial.print(digitalRead(SensorCheckTable_L));  Serial.print(",");
    Serial.print(digitalRead(SensorCheckTable_R));  Serial.print(",");
    Serial.print(digitalRead(SensorBSlidBreakDown));Serial.print(",");
    Serial.print(digitalRead(SensorBSlidBreakUp));  Serial.print(",");
    Serial.print(digitalRead(SensorCheckBottle));   Serial.print(",");
    Serial.print(digitalRead(SensorCheckBox));     Serial.print(",");
    Serial.print(digitalRead(SW1));                 Serial.print(",");
    Serial.print(digitalRead(SW2));                 Serial.print(",");
    Serial.println(digitalRead(SW3)); 
    lastTime = millis();
  }
}

// --- ฟังก์ชันควบคุมมอเตอร์อื่นๆ (คงเดิม) ---
void SetSlideBottle(int pos){
  if(!enableBottleControl){ setMotor(M2_PWM, M2_DIR, 0); return; }
  if(pos == 1){
    if(!digitalRead(SensorCheckBottle)) setMotor(M2_PWM, M2_DIR, 0);
    else setMotor(M2_PWM, M2_DIR, 255);
  }
  else if(pos == 2) setMotor(M2_PWM, M2_DIR, -255);
  else setMotor(M2_PWM, M2_DIR, 0);
}

void SetSlideBucketBottle(int pos){
  setMotor(M1_PWM, M1_DIR, (float)pos);
}

bool ControlSlidBox_Updown(int pos) {
  if (!enableSlidControl) { setMotor(M3_PWM, M3_DIR, 0); return false; }
  bool state = false;
  if (pos == Box_Up) {
    if (!digitalRead(SensorBSlidBreakUp) || !digitalRead(SensorCheckBox)) {
      setMotor(M3_PWM, M3_DIR, 0); enableSlidControl = false; state = true;
    } else { setMotor(M3_PWM, M3_DIR, 150); state = false; }
  } 
  else if (pos == Box_Down) {
    if (!digitalRead(SensorBSlidBreakDown)) {
      setMotor(M3_PWM, M3_DIR, 0); enableSlidControl = false; state = true;
    } else { setMotor(M3_PWM, M3_DIR, -150); state = false; }
  } 
  return state;
}

void setMotor(int p_pwm, int p_dir, float val) {
  int pwm = (int)fabs(val);
  if(pwm > 255) pwm = 255;
  if(pwm < 10) pwm = 0; 
  if (p_pwm == M1_PWM) {
    if(val == 1){ digitalWrite(M1_PWM, 1); digitalWrite(p_dir, 1); }
    else if(val == 2){ digitalWrite(M1_PWM, 1); digitalWrite(p_dir, 0); }
    else { digitalWrite(M1_PWM, 0); }
  } 
  else if (p_pwm == M2_PWM) {
    digitalWrite(p_dir, val >= 0 ? HIGH : LOW);
    tim4->setCaptureCompare(2, pwm, RESOLUTION_8B_COMPARE_FORMAT);
  } 
  else if (p_pwm == M3_PWM) {
    digitalWrite(p_dir, val >= 0 ? HIGH : LOW);
    tim4->setCaptureCompare(3, pwm, RESOLUTION_8B_COMPARE_FORMAT);
  }
}