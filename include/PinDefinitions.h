#ifndef PIN_DEFINITIONS_H
#define PIN_DEFINITIONS_H

// MQ2烟雾传感器引脚
#define MQ2_AO        34  // 模拟输出（ESP32 ADC1通道）

// 火焰传感器引脚
#define FLAME_AO      35  // 模拟输出（ESP32 ADC1通道）

// SG90舵机引脚（模拟喷头控制）
#define SERVO_PIN     2  // 信号引脚

// 设备ID和模拟地理位置（用于多设备组网和定位）
#define DEVICE_ID     "BALCONY_FIRE_SYSTEM_001"
#define DEVICE_LAT    31.2304  // 模拟纬度（上海）
#define DEVICE_LNG    121.4737  // 模拟经度（上海）
#define LOCATION_NAME "阳台区域"  // 位置描述

#endif // PIN_DEFINITIONS_H