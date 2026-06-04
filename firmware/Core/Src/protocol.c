/* protocol.c */
#include "protocol.h"
#include "usart.h"
#include "signal_gen.h"
#include "oscilloscope.h"

static uint8_t cmd_buffer[CMD_FRAME_SIZE];
static uint8_t cmd_index = 0;
static uint8_t cmd_received = 0;

/* 校验和计算 */
static uint8_t CalcChecksum(uint8_t *data, uint8_t len)
{
    uint8_t sum = 0;
    for (uint8_t i = 0; i < len; i++)
        sum += data[i];
    return sum;
}

/* 解析并执行命令 */
static void ExecuteCommand(uint8_t *frame)
{
    uint8_t cmd = frame[1];
    uint16_t param1 = (frame[3] << 8) | frame[4];
    uint16_t param2 = (frame[5] << 8) | frame[6];
    
    switch (cmd)
    {
        case CMD_SET_WAVE_TYPE:
            SignalGen_SetWaveType((uint8_t)param1);
            break;
        case CMD_SET_FREQ:
            SignalGen_SetFrequency(param1);
            break;
        case CMD_SET_AMPLITUDE:
            SignalGen_SetAmplitude(param1);
            break;
        case CMD_SET_DC_OFFSET:
            SignalGen_SetDCOffset(param1);
            break;
        case CMD_SIG_START:
            SignalGen_Start();
            break;
        case CMD_SIG_STOP:
            SignalGen_Stop();
            break;
        case CMD_SCOPE_CONFIG:
            Oscilloscope_SetSampleRate(param1);
            Oscilloscope_SetTriggerMode((uint8_t)param2);
            break;
        case CMD_SCOPE_START:
            Oscilloscope_Start();
            break;
        case CMD_SCOPE_STOP:
            Oscilloscope_Stop();
            break;
        default:
            break;
    }
}

/* 处理串口接收的命令 */
void Protocol_ProcessCommand(void)
{
    while (USART2_DataAvailable())
    {
        uint8_t byte = USART2_GetByte();
        
        /* 帧同步：寻找帧头 */
        if (cmd_index == 0 && byte != CMD_FRAME_HEADER)
            continue;
        
        cmd_buffer[cmd_index++] = byte;
        
        /* 接收到完整帧 */
        if (cmd_index >= CMD_FRAME_SIZE)
        {
            cmd_index = 0;
            
            /* 校验 */
            uint8_t checksum = CalcChecksum(cmd_buffer, CMD_FRAME_SIZE - 1);
            if (checksum == cmd_buffer[CMD_FRAME_SIZE - 1])
            {
                ExecuteCommand(cmd_buffer);
            }
        }
    }
}

/* 发送波形数据到PC */
void Protocol_SendWaveformData(void)
{
    if (!Oscilloscope_IsDataReady())
        return;
    
    uint16_t *data = Oscilloscope_GetData();
    uint16_t data_len = SCOPE_BUFFER_SIZE;
    
    /* 构建数据帧 */
    uint8_t frame[3 + SCOPE_BUFFER_SIZE * 2 + 1]; /* 帧头+长度+状态+数据+校验 */
    uint16_t index = 0;
    
    frame[index++] = DATA_FRAME_HEADER;
    frame[index++] = (data_len * 2) & 0xFF;  /* 数据长度（字节） */
    frame[index++] = 0x01;  /* 状态标志：数据就绪 */
    
    /* ADC数据（每个点2字节，高字节在前） */
    for (uint16_t i = 0; i < data_len; i++)
    {
        frame[index++] = (data[i] >> 8) & 0xFF;
        frame[index++] = data[i] & 0xFF;
    }
    
    /* 校验和 */
    frame[index] = CalcChecksum(frame, index);
    index++;
    
    /* 发送 */
    USART2_SendData(frame, index);
}