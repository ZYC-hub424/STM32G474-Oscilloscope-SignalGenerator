/* dac.c */
#include "dac.h"

DAC_HandleTypeDef hdac1;

void MX_DAC1_Init(void)
{
    DAC_ChannelConfTypeDef sConfig = {0};
    
    __HAL_RCC_DAC1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    /* PA0 配置为模拟模式 */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    hdac1.Instance = DAC1;
    HAL_DAC_Init(&hdac1);
    
    sConfig.DAC_Trigger = DAC_TRIGGER_NONE;   /* 软件触发，后续改为定时器触发 */
    sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
    HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1);
}

void DAC1_SetValue(uint16_t value)
{
    HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, value);
    HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
}