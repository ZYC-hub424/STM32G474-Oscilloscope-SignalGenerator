/* main.c - STM32G474 示波器与信号发生器 主程序 */
#include "main.h"
#include "signal_gen.h"
#include "oscilloscope.h"
#include "protocol.h"

/* 全局变量 */
SignalGen_TypeDef signal_gen = {
    .wave_type = WAVE_SINE,
    .frequency = 1000,
    .amplitude = 2048,    /* 约1.65V */
    .dc_offset = 2048,    /* 约1.65V */
    .enabled = 0
};

Oscilloscope_TypeDef oscilloscope = {
    .sample_rate = 100000,
    .trigger_mode = TRIGGER_NONE,
    .enabled = 0
};

int main(void)
{
    /* HAL库初始化 */
    HAL_Init();
    
    /* 系统时钟配置：170MHz */
    SystemClock_Config();
    
    /* 外设初始化 */
    MX_USART2_UART_Init();       /* 串口初始化 PA2/PA3 */
    MX_DAC1_Init();               /* DAC初始化 PA0 */
    MX_ADC1_Init();               /* ADC初始化 PA4 */
    SignalGen_Init();             /* 信号发生器初始化 */
    Oscilloscope_Init();          /* 示波器初始化 */
    
    /* 主循环 */
    while (1)
    {
        /* 处理串口接收命令 */
        Protocol_ProcessCommand();
        
        /* 信号发生器：DMA自动输出，无需主循环处理 */
        
        /* 示波器：检查数据是否就绪 */
        if (Oscilloscope_IsDataReady())
        {
            /* 通过串口发送采样数据到PC */
            Protocol_SendWaveformData();
        }
    }
}

/* 系统时钟配置：HSI→PLL→170MHz */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    /* HSI 16MHz → PLL → 170MHz */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV8;    /* 16/8 = 2MHz */
    RCC_OscInitStruct.PLL.PLLN = 170;               /* 2*85 = 170MHz  - actually wait, this needs to be adjusted */
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
        Error_Handler();
    
    /* 时钟树配置 */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
        Error_Handler();
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
        /* 错误处理：可在此加入LED指示 */
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    /* 用户自定义断言处理 */
}
#endif