#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// --- Pin Definitions ---
#define SW_1 PB12
#define SW_2 PB13
#define LimitBoxBUp PB0
#define LimitBoxBDw PB1
#define LimitBoxBOut PA6
#define LimitBoxBIn PA7
#define SensorbottleL_Check PB14
#define SensorbottleL_B_UP PA5
#define SensorbottleL_B_DW PA4
#define SensorbottleR_Check PA8
#define SensorbottleR_B_UP PA2
#define SensorbottleR_B_DW PA3
#define SensorCheckBoxUp PB15

#define MotorbottleL_PWM PB4
#define MotorbottleL_INT PB5

#define MotorbottleR_PWM PA11
#define MotorbottleR_INT PA12

#define MotorBox_PWM PB9
#define MotorBox_INT PB3

#define MotorSlideIO_PWM PB8
#define MotorSlideIO_INT PA15

// --- PCA9685 Setup ---
TwoWire myWire(PB7, PB6);
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40, myWire);
#define SERVOMIN  150 
#define SERVOMAX  600 

// --- Global Variables ---
int ControlbottleL_State = 0;
int ControlbottleR_State = 0;
int ControlBox_State = 0;
int ControlSlideIO_State = 0;

unsigned long lastSensorPub = 0;
const unsigned long sensorInterval = 50; // ส่งข้อมูลทุก 50ms

// --- Functions ---
int angleToTicks(int angle) {
  return map(constrain(angle, 0, 180), 0, 180, SERVOMIN, SERVOMAX);
}

void ControlbottleL(int State) {
  switch (State) {
    case 1:
      if (digitalRead(SensorbottleL_B_UP) == 0 || digitalRead(SensorbottleL_Check) == 0) {
        analogWrite(MotorbottleL_PWM, 0); 
        digitalWrite(MotorbottleL_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlbottleL_State = 0;
      } else {
        analogWrite(MotorbottleL_PWM, 100); 
        digitalWrite(MotorbottleL_INT, 1);
      }
      break;
    case 2:
      if (digitalRead(SensorbottleL_B_DW) == 0) {
        analogWrite(MotorbottleL_PWM, 0); 
        digitalWrite(MotorbottleL_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlbottleL_State = 0;
      } else {
        analogWrite(MotorbottleL_PWM, 100); 
        digitalWrite(MotorbottleL_INT, 0);
      }
      break;
    case 0:
      analogWrite(MotorbottleL_PWM, 0); 
      digitalWrite(MotorbottleL_INT, 0); // หยุดมอเตอร์ (0, 0)
      break;
  }
}

void ControlbottleR(int State) {
  switch (State) {
    case 1:
      if (digitalRead(SensorbottleR_B_UP) == 0 || digitalRead(SensorbottleR_Check) == 0) {
        analogWrite(MotorbottleR_PWM, 0); 
        digitalWrite(MotorbottleR_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlbottleR_State = 0;
      } else {
        analogWrite(MotorbottleR_PWM, 100); 
        digitalWrite(MotorbottleR_INT, 0); 
      }
      break;
    case 2:
      if (digitalRead(SensorbottleR_B_DW) == 0) {
        analogWrite(MotorbottleR_PWM, 0); 
        digitalWrite(MotorbottleR_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlbottleR_State = 0;
      } else {
        analogWrite(MotorbottleR_PWM, 100); 
        digitalWrite(MotorbottleR_INT, 1); 
      }
      break;
    case 0:
      analogWrite(MotorbottleR_PWM, 0); 
      digitalWrite(MotorbottleR_INT, 0); // หยุดมอเตอร์ (0, 0)
      break;
  }
}

void ControlBox(int State) {
  switch (State) {
    case 1:
      if (digitalRead(LimitBoxBUp) == 0 || digitalRead(SensorCheckBoxUp) == 0) {
        analogWrite(MotorBox_PWM, 0); 
        digitalWrite(MotorBox_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlBox_State = 0;
      } else {
        analogWrite(MotorBox_PWM, 180); 
        digitalWrite(MotorBox_INT, 0);
      }
      break;
    case 2:
      if (digitalRead(LimitBoxBDw) == 0) {
        analogWrite(MotorBox_PWM, 0); 
        digitalWrite(MotorBox_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlBox_State = 0;
      } else {
        analogWrite(MotorBox_PWM, 180); 
        digitalWrite(MotorBox_INT, 1);
      }
      break;
    case 0:
      analogWrite(MotorBox_PWM, 0); 
      digitalWrite(MotorBox_INT, 0); // หยุดมอเตอร์ (0, 0)
      break;
  }
}

void ControlSlideIO(int State) {
  switch (State) {
    case 1:
      if (digitalRead(LimitBoxBOut) == 0) {
        analogWrite(MotorSlideIO_PWM, 0); 
        digitalWrite(MotorSlideIO_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlSlideIO_State = 0;
      } else {
        analogWrite(MotorSlideIO_PWM, 180); 
        digitalWrite(MotorSlideIO_INT, 1);
      }
      break;
    case 2:
      if (digitalRead(LimitBoxBIn) == 0) {
        analogWrite(MotorSlideIO_PWM, 0); 
        digitalWrite(MotorSlideIO_INT, 0); // หยุดมอเตอร์ (0, 0)
        ControlSlideIO_State = 0;
      } else {
        analogWrite(MotorSlideIO_PWM, 180); 
        digitalWrite(MotorSlideIO_INT, 0);
      }
      break;
    case 0:
      analogWrite(MotorSlideIO_PWM, 0); 
      digitalWrite(MotorSlideIO_INT, 0); // หยุดมอเตอร์ (0, 0)
      break;
  }
}

void setup() {
  Serial.begin(115200);

  // --- Pin Config ---
  int inputs[] = {LimitBoxBUp, LimitBoxBDw, LimitBoxBOut, LimitBoxBIn, SW_1, SW_2, 
                  SensorbottleL_B_UP, SensorbottleL_B_DW, SensorbottleR_B_UP, 
                  SensorbottleR_B_DW, SensorbottleL_Check, SensorbottleR_Check, SensorCheckBoxUp};
  for(int p : inputs) pinMode(p, INPUT_PULLUP);

  pinMode(MotorbottleL_PWM, OUTPUT); pinMode(MotorbottleL_INT, OUTPUT);
  pinMode(MotorbottleR_PWM, OUTPUT); pinMode(MotorbottleR_INT, OUTPUT);
  pinMode(MotorBox_PWM, OUTPUT); pinMode(MotorBox_INT, OUTPUT);
  pinMode(MotorSlideIO_PWM, OUTPUT); pinMode(MotorSlideIO_INT, OUTPUT);

  // --- PCA9685 ---
  myWire.begin();
  pca.begin();
  pca.setPWMFreq(50);
  for(int i=0; i<16; i++) pca.setPWM(i, 0, angleToTicks(90));
}

void parseCommand(String cmd) {
  char type = cmd.charAt(0);
  String data = cmd.substring(2); // ตัดตัวอักษรแรกและคอมม่าออก

  if (type == 'C') { // Control States command: C,bottleL,bottleR,box,slide
    int firstIdx = data.indexOf(',');
    int secondIdx = data.indexOf(',', firstIdx + 1);
    int thirdIdx = data.indexOf(',', secondIdx + 1);

    if (firstIdx != -1 && secondIdx != -1 && thirdIdx != -1) {
      ControlbottleL_State = data.substring(0, firstIdx).toInt();
      ControlbottleR_State = data.substring(firstIdx + 1, secondIdx).toInt();
      ControlBox_State = data.substring(secondIdx + 1, thirdIdx).toInt();
      ControlSlideIO_State = data.substring(thirdIdx + 1).toInt();
    }
  } 
  else if (type == 'V') { // Servo command: V,channel,angle
    int commaIdx = data.indexOf(',');
    if (commaIdx != -1) {
      int channel = data.substring(0, commaIdx).toInt();
      int angle = data.substring(commaIdx + 1).toInt();
      if (channel >= 0 && channel <= 15) {
        pca.setPWM(channel, 0, angleToTicks(angle));
      }
    }
  }
}

void loop() {
  // รับคำสั่งจาก Serial
  if (Serial.available() > 0) {
    String incoming = Serial.readStringUntil('\n');
    if (incoming.length() > 0) {
      parseCommand(incoming);
    }
  }

  // Motor Control Logic
  ControlbottleL(ControlbottleL_State);
  ControlbottleR(ControlbottleR_State);
  ControlBox(ControlBox_State);
  ControlSlideIO(ControlSlideIO_State);

  // ส่งสถานะเซนเซอร์กลับไปที่ ROS
  if (millis() - lastSensorPub >= sensorInterval) {
    lastSensorPub = millis();
    Serial.print("S,");
    Serial.print(digitalRead(LimitBoxBUp)); Serial.print(",");
    Serial.print(digitalRead(LimitBoxBDw)); Serial.print(",");
    Serial.print(digitalRead(LimitBoxBOut)); Serial.print(",");
    Serial.print(digitalRead(LimitBoxBIn)); Serial.print(",");
    Serial.print(digitalRead(SW_1)); Serial.print(",");
    Serial.print(digitalRead(SW_2)); Serial.print(",");
    Serial.print(digitalRead(SensorbottleL_B_UP)); Serial.print(",");
    Serial.print(digitalRead(SensorbottleL_B_DW)); Serial.print(",");
    Serial.print(digitalRead(SensorbottleR_B_UP)); Serial.print(",");
    Serial.print(digitalRead(SensorbottleR_B_DW)); Serial.print(",");
    Serial.print(digitalRead(SensorbottleL_Check)); Serial.print(",");
    Serial.print(digitalRead(SensorbottleR_Check)); Serial.print(",");
    Serial.println(digitalRead(SensorCheckBoxUp)); 
  }
}