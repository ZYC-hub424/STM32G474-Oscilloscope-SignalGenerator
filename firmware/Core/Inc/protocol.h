/* protocol.h */
#ifndef __PROTOCOL_H
#define __PROTOCOL_H

#include "main.h"

/* 命令码 */
#define CMD_SET_WAVE_TYPE   0x01
#define CMD_SET_FREQ        0x02
#define CMD_SET_AMPLITUDE   0x03
#define CMD_SET_DC_OFFSET   0x04
#define CMD_SIG_START       0x05
#define CMD_SIG_STOP        0x06
#define CMD_SCOPE_CONFIG    0x10
#define CMD_SCOPE_START     0x11
#define CMD_SCOPE_STOP      0x12

/* 帧定义 */
#define CMD_FRAME_HEADER    0xAA
#define DATA_FRAME_HEADER   0xBB
#define CMD_FRAME_SIZE      8

void Protocol_ProcessCommand(void);
void Protocol_SendWaveformData(void);

#endif /* __PROTOCOL_H */