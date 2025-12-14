#ifndef SENSOR_DRIVER_H
#define SENSOR_DRIVER_H

#include <Arduino.h>
#include "PinDefinitions.h"

// 传感器阈值配置（可按需调整）
#define SMOKE_THRESHOLD    800   // MQ2模拟值阈值
#define FLAME_THRESHOLD    800   // 火焰传感器模拟值阈值

// 传感器置信度权重（用于数据融合）
#define SMOKE_CONFIDENCE_WEIGHT    0.6  // 烟雾传感器权重
#define FLAME_CONFIDENCE_WEIGHT    0.8  // 火焰传感器权重
#define FUSION_CONFIDENCE_THRESHOLD 0.7 // 融合后置信度阈值

// 传感器数据结构体（封装读取结果，便于传递）
typedef struct {
  int mq2_ao;     // MQ2模拟值（0-4095）
  int flame_ao;   // 火焰模拟值（0-4095）
  bool is_smoke;  // 是否检测到烟雾
  bool is_flame;  // 是否检测到火焰
  float smoke_confidence;  // 烟雾检测置信度（0-1）
  float flame_confidence;  // 火焰检测置信度（0-1）
  float fusion_confidence; // 融合后置信度（0-1）
  bool is_alarm;  // 最终报警状态
} SensorData;

// 函数声明
void sensorInit();                // 传感器初始化
SensorData readAllSensors();      // 读取所有传感器数据
void calculateConfidence(SensorData &data); // 计算传感器置信度
void dataFusion(SensorData &data); // 数据融合算法
void printSensorData(SensorData); // 打印传感器数据（调试用）

#endif // SENSOR_DRIVER_H