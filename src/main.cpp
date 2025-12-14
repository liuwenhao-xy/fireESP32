#include <Arduino.h>
#include "PinDefinitions.h"
#include "SensorDriver.h"
#include "ServoDriver.h"

// APP推送相关定义
#define APP_PUSH_INTERVAL 3000  // 推送间隔（毫秒）
unsigned long lastPushTime = 0;

// 模拟APP推送函数（实际项目中可替换为MQTT、HTTP等真实推送）
void simulateAppPush(SensorData data) {
  if (millis() - lastPushTime < APP_PUSH_INTERVAL) {
    return; // 避免频繁推送
  }
  
  lastPushTime = millis();
  
  Serial.println("\n📱 [APP推送] 火灾报警信息");
  Serial.print("   设备ID: "); Serial.println(DEVICE_ID);
  Serial.print("   位置: "); Serial.print(LOCATION_NAME);
  Serial.print(" ("); Serial.print(DEVICE_LAT, 6); Serial.print(", "); Serial.print(DEVICE_LNG, 6); Serial.println(")");
  Serial.print("   报警类型: ");
  if (data.is_smoke && data.is_flame) {
    Serial.println("烟雾+火焰双重报警");
  } else if (data.is_smoke) {
    Serial.println("烟雾报警");
  } else if (data.is_flame) {
    Serial.println("火焰报警");
  }
  Serial.print("   融合置信度: "); Serial.print(data.fusion_confidence * 100, 1); Serial.println("%");
  Serial.print("   时间: "); Serial.println(millis());
  Serial.println("   建议: 请立即检查并采取灭火措施！");
}

void setup() {
  // 1. 串口初始化（调试用）
  Serial.begin(115200);
  delay(1000); // 串口稳定延时

  // 2. 系统信息打印
  Serial.println("=========================================");
  Serial.println("阳台火焰烟雾双防系统启动中...");
  Serial.print("设备ID: "); Serial.println(DEVICE_ID);
  Serial.print("位置: "); Serial.print(LOCATION_NAME);
  Serial.print(" ("); Serial.print(DEVICE_LAT, 6); Serial.print(", "); Serial.print(DEVICE_LNG, 6); Serial.println(")");
  Serial.println("=========================================");

  // 3. 硬件初始化（按模块拆分）
  sensorInit();  // 传感器初始化
  servoInit();   // 舵机（喷头）初始化

  Serial.println("系统初始化完成，开始监测...");
  Serial.println("------------------------");
}

void loop() {
  // 1. 读取传感器数据（含数据融合）
  SensorData sensorData = readAllSensors();

  // 2. 打印传感器数据（调试）
  printSensorData(sensorData);

  // 3. 喷头控制逻辑
  if (sensorData.is_alarm) {
    servoAlarmAction();     // 报警：开启喷头
    servoSprayPattern();    // 执行模拟喷雾模式
    simulateAppPush(sensorData);  // 模拟APP推送报警信息
  } else {
    servoReset();           // 正常：关闭喷头
  }

  // 4. 延时降低检测频率（可调整）
  delay(500);
  Serial.println("------------------------");
}