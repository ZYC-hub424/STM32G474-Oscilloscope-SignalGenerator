/* oscilloscope.h */
#ifndef __OSCILLOSCOPE_H
#define __OSCILLOSCOPE_H

#include "main.h"

#define SCOPE_BUFFER_SIZE 1024  /* 采样缓冲区大小 */

void Oscilloscope_Init(void);
void Oscilloscope_SetSampleRate(uint32_t rate);
void Oscilloscope_SetTriggerMode(uint8_t mode);
void Oscilloscope_Start(void);
void Oscilloscope_Stop(void);
uint8_t Oscilloscope_IsDataReady(void);
uint16_t* Oscilloscope_GetData(void);

#endif /* __OSCILLOSCOPE_H */