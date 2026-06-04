/* adc.h */
#ifndef __ADC_H
#define __ADC_H

#include "stm32g4xx.h"

extern ADC_HandleTypeDef hadc1;

void MX_ADC1_Init(void);
void ADC1_Start_DMA(uint32_t *buffer, uint32_t length);
uint32_t ADC1_GetValue(void);

#endif /* __ADC_H */