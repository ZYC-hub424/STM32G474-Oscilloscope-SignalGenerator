/* oscilloscope.c */
#include "oscilloscope.h"
#include "adc.h"

static uint32_t adc_buffer[SCOPE_BUFFER_SIZE];  /* ADC采样缓冲区 */
static uint16_t scope_data[SCOPE_BUFFER_SIZE];   /* 压缩后的数据 */
static volatile uint8_t data_ready = 0;
static uint8_t is_running = 0;

void Oscilloscope_Init(void)
{
    /* ADC已经在MX_ADC1_Init中初始化 */
}

void Oscilloscope_SetSampleRate(uint32_t rate)
{
    /* 调整定时器触发频率来控制采样率 */
}

void Oscilloscope_SetTriggerMode(uint8_t mode)
{
    /* 设置触发模式 */
}

void Oscilloscope_Start(void)
{
    is_running = 1;
    data_ready = 0;
    ADC1_Start_DMA(adc_buffer, SCOPE_BUFFER_SIZE);
}

void Oscilloscope_Stop(void)
{
    is_running = 0;
    HAL_ADC_Stop_DMA(&hadc1);
}

uint8_t Oscilloscope_IsDataReady(void)
{
    return data_ready;
}

uint16_t* Oscilloscope_GetData(void)
{
    data_ready = 0;
    return scope_data;
}

/* ADC DMA转换完成回调 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance == ADC1 && is_running)
    {
        /* 将12位ADC数据压缩为16位（实际PC端需要12位） */
        for (int i = 0; i < SCOPE_BUFFER_SIZE; i++)
        {
            scope_data[i] = (uint16_t)(adc_buffer[i] & 0x0FFF);
        }
        data_ready = 1;
        
        /* 重新启动DMA采样 */
        ADC1_Start_DMA(adc_buffer, SCOPE_BUFFER_SIZE);
    }
}