/* signal_gen.h */
#ifndef __SIGNAL_GEN_H
#define __SIGNAL_GEN_H

#include "main.h"

#define WAVE_TABLE_SIZE 256  /* 波形表点数 */

void SignalGen_Init(void);
void SignalGen_SetWaveType(uint8_t type);
void SignalGen_SetFrequency(uint32_t freq_hz);
void SignalGen_SetAmplitude(uint16_t amp);
void SignalGen_SetDCOffset(uint16_t offset);
void SignalGen_Start(void);
void SignalGen_Stop(void);
void SignalGen_GenerateWaveTable(void);

#endif /* __SIGNAL_GEN_H */