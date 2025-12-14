#ifndef SERVO_DRIVER_H
#define SERVO_DRIVER_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "PinDefinitions.h"

// 舵机角度配置（模拟喷头控制）
#define SERVO_INIT_ANGLE   0    // 初始角度（喷头关闭/归位）
#define SERVO_ALARM_ANGLE  90   // 报警角度（喷头开启/喷射）

// 函数声明
void servoInit();                // 舵机初始化
void servoSetAngle(int angle);   // 设置舵机角度
void servoAlarmAction();         // 报警时喷头动作（开启）
void servoReset();               // 喷头归位（关闭）
void servoSprayPattern();        // 模拟灭火喷雾模式

#endif // SERVO_DRIVER_H

// 火焰传感器引脚
#define FLAME_AO      35  // 模拟输出（ESP32 ADC1通道）
//#define FLAME_DO      36  // 数字输出（如果有的话）