#include "ServoDriver.h"

// 全局舵机对象（仅在本文件可见）
static Servo sg90_servo;

// 舵机初始化
void servoInit() {
  sg90_servo.attach(SERVO_PIN);
  servoReset(); // 初始化后归位（关闭喷头）
}

// 设置舵机角度（0-180°）
void servoSetAngle(int angle) {
  // 限制角度范围，避免舵机损坏
  angle = constrain(angle, 0, 180);
  sg90_servo.write(angle);
}

// 报警时喷头动作（开启）
void servoAlarmAction() {
  servoSetAngle(SERVO_ALARM_ANGLE);
  Serial.println("🚿 喷头已开启！开始模拟灭火...");
}

// 喷头归位（关闭）
void servoReset() {
  servoSetAngle(SERVO_INIT_ANGLE);
  Serial.println("🛑 喷头已关闭！");
}

// 模拟灭火喷雾模式（来回转动喷头增加覆盖范围）
void servoSprayPattern() {
  static unsigned long lastChangeTime = 0;
  static int direction = 1; // 1表示正转，-1表示反转
  static int currentAngle = SERVO_ALARM_ANGLE;
  
  // 每300毫秒改变一次角度，模拟扫描喷雾效果
  if (millis() - lastChangeTime > 300) {
    lastChangeTime = millis();
    
    // 调整角度
    currentAngle += direction * 15;
    
    // 边界检查
    if (currentAngle > 135) { // 最大角度
      currentAngle = 135;
      direction = -1;
    } else if (currentAngle < 45) { // 最小角度
      currentAngle = 45;
      direction = 1;
    }
    
    servoSetAngle(currentAngle);
  }
}