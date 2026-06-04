/* dac.h */
#ifndef __DAC_H
#define __DAC_H

#include "stm32g4xx.h"

extern DAC_HandleTypeDef hdac1;

void MX_DAC1_Init(void);
void DAC1_SetValue(uint16_t value);

#endif /* __DAC_H */