#include "SensorDriver.h"

// 传感器初始化（配置引脚模式）
void sensorInit() {
  // 配置传感器引脚模式
  pinMode(MQ2_AO, INPUT);     // MQ2 烟雾传感器（模拟输入）
  pinMode(FLAME_AO, INPUT);   // 火焰传感器（模拟输入）
}

// 读取所有传感器数据并返回封装后的结构体
SensorData readAllSensors() {
  SensorData data;
  
  // 读取模拟值
  data.mq2_ao = analogRead(MQ2_AO);
  data.flame_ao = analogRead(FLAME_AO);
  
  // 初步判断是否检测到烟雾/火焰
  data.is_smoke = (data.mq2_ao > SMOKE_THRESHOLD);
  data.is_flame = (data.flame_ao > FLAME_THRESHOLD);
  
  // 计算传感器置信度
  calculateConfidence(data);
  
  // 应用数据融合算法
  dataFusion(data);
  
  return data;
}

// 计算传感器置信度（0-1范围）
void calculateConfidence(SensorData &data) {
  // 烟雾传感器置信度计算（基于模拟值与阈值的比例）
  if (data.mq2_ao < SMOKE_THRESHOLD) {
    data.smoke_confidence = 0.0;
  } else {
    // 置信度随数值增加而增加，但不超过1.0
    data.smoke_confidence = constrain((float)(data.mq2_ao - SMOKE_THRESHOLD) / 2000.0, 0.0, 1.0);
  }
  
  // 火焰传感器置信度计算（基于模拟值与阈值的比例）
  if (data.flame_ao < FLAME_THRESHOLD) {
    data.flame_confidence = 0.0;
  } else {
    // 置信度随数值增加而增加，但不超过1.0
    data.flame_confidence = constrain((float)(data.flame_ao - FLAME_THRESHOLD) / 2000.0, 0.0, 1.0);
  }
}

// 数据融合算法（基于加权置信度）
void dataFusion(SensorData &data) {
  // 使用加权平均法融合置信度
  float total_weight = SMOKE_CONFIDENCE_WEIGHT + FLAME_CONFIDENCE_WEIGHT;
  data.fusion_confidence = (data.smoke_confidence * SMOKE_CONFIDENCE_WEIGHT + 
                            data.flame_confidence * FLAME_CONFIDENCE_WEIGHT) / total_weight;
  
  // 结合原始检测结果和融合置信度判断最终报警状态
  data.is_alarm = (data.is_smoke || data.is_flame) && (data.fusion_confidence >= FUSION_CONFIDENCE_THRESHOLD);
}

// 打印传感器数据到串口（调试用）
void printSensorData(SensorData data) {
  Serial.print("=== 传感器数据 === ");
  Serial.print(" | MQ2模拟值:"); Serial.print(data.mq2_ao);
  Serial.print(" | 火焰模拟值:"); Serial.print(data.flame_ao);
  Serial.print(" | 烟雾置信度:"); Serial.print(data.smoke_confidence, 2);
  Serial.print(" | 火焰置信度:"); Serial.print(data.flame_confidence, 2);
  Serial.print(" | 融合置信度:"); Serial.println(data.fusion_confidence, 2);

  // 状态提示
  if (data.is_alarm) {
    Serial.println("🔥🔥🔥 火灾报警！数据融合确认危险！");
  } else {
    if (data.is_smoke) Serial.println("⚠️  检测到烟雾（未达融合报警阈值）");
    if (data.is_flame) Serial.println("⚠️  检测到火焰（未达融合报警阈值）");
    if (!data.is_smoke && !data.is_flame) Serial.println("🟢 环境正常");
  }
}