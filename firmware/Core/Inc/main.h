/* main.h - STM32G474 示波器与信号发生器 */
#ifndef __MAIN_H
#define __MAIN_H

#include "stm32g4xx.h"
#include "usart.h"
#include "dac.h"
#include "adc.h"

/* 系统时钟定义 */
#define SYSTEM_CLOCK 170000000UL  /* 170MHz */

/* 信号发生器参数 */
typedef struct {
    uint8_t wave_type;    /* 1:正弦 2:三角 3:方波 4:直流 */
    uint32_t frequency;   /* 频率(Hz) */
    uint16_t amplitude;   /* 幅度(DAC值 0~4095) */
    uint16_t dc_offset;   /* 直流偏置(DAC值 0~4095) */
    uint8_t enabled;      /* 使能标志 */
} SignalGen_TypeDef;

/* 波形类型 */
#define WAVE_SINE     1
#define WAVE_TRIANGLE 2
#define WAVE_SQUARE   3
#define WAVE_DC       4

/* 示波器参数 */
typedef struct {
    uint32_t sample_rate; /* 采样率(Hz) */
    uint8_t trigger_mode; /* 0:连续 1:上升沿 2:下降沿 */
    uint8_t enabled;      /* 使能标志 */
} Oscilloscope_TypeDef;

/* 触发模式 */
#define TRIGGER_NONE     0
#define TRIGGER_RISING   1
#define TRIGGER_FALLING  2

/* 函数声明 */
void SystemClock_Config(void);
void Error_Handler(void);

#endif /* __MAIN_H */