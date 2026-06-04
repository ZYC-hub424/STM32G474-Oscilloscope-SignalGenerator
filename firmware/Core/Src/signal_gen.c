/* signal_gen.c */
#include "signal_gen.h"
#include "dac.h"
#include <math.h>

static uint16_t wave_table[WAVE_TABLE_SIZE];  /* 波形查找表 */
static uint8_t current_wave_type = WAVE_SINE;
static uint32_t current_frequency = 1000;
static uint16_t current_amplitude = 2048;
static uint16_t current_offset = 2048;
static uint8_t is_running = 0;

/* 正弦波查表法生成 */
static void GenerateSineTable(uint16_t *table, uint16_t amp, uint16_t offset)
{
    for (int i = 0; i < WAVE_TABLE_SIZE; i++)
    {
        double angle = 2.0 * M_PI * i / WAVE_TABLE_SIZE;
        table[i] = (uint16_t)(amp * (sin(angle) + 1.0) / 2.0 + offset - amp / 2);
        if (table[i] > 4095) table[i] = 4095;
    }
}

/* 三角波生成 */
static void GenerateTriangleTable(uint16_t *table, uint16_t amp, uint16_t offset)
{
    for (int i = 0; i < WAVE_TABLE_SIZE; i++)
    {
        double val;
        if (i < WAVE_TABLE_SIZE / 2)
            val = (double)i / (WAVE_TABLE_SIZE / 2);
        else
            val = 2.0 - (double)i / (WAVE_TABLE_SIZE / 2);
        table[i] = (uint16_t)(val * amp + offset - amp / 2);
        if (table[i] > 4095) table[i] = 4095;
    }
}

/* 方波生成（50%占空比） */
static void GenerateSquareTable(uint16_t *table, uint16_t amp, uint16_t offset)
{
    for (int i = 0; i < WAVE_TABLE_SIZE; i++)
    {
        if (i < WAVE_TABLE_SIZE / 2)
            table[i] = (uint16_t)(offset + amp / 2);
        else
            table[i] = (uint16_t)(offset - amp / 2);
        if (table[i] > 4095) table[i] = 4095;
    }
}

void SignalGen_Init(void)
{
    /* 默认生成正弦波 */
    SignalGen_GenerateWaveTable();
}

void SignalGen_GenerateWaveTable(void)
{
    switch (current_wave_type)
    {
        case WAVE_SINE:
            GenerateSineTable(wave_table, current_amplitude, current_offset);
            break;
        case WAVE_TRIANGLE:
            GenerateTriangleTable(wave_table, current_amplitude, current_offset);
            break;
        case WAVE_SQUARE:
            GenerateSquareTable(wave_table, current_amplitude, current_offset);
            break;
        case WAVE_DC:
            wave_table[0] = current_offset;
            break;
        default:
            GenerateSineTable(wave_table, current_amplitude, current_offset);
            break;
    }
}

void SignalGen_SetWaveType(uint8_t type)
{
    current_wave_type = type;
    if (is_running) SignalGen_GenerateWaveTable();
}

void SignalGen_SetFrequency(uint32_t freq_hz)
{
    current_frequency = freq_hz;
    /* 此处需要配置定时器频率 */
}

void SignalGen_SetAmplitude(uint16_t amp)
{
    if (amp > 4095) amp = 4095;
    current_amplitude = amp;
    if (is_running) SignalGen_GenerateWaveTable();
}

void SignalGen_SetDCOffset(uint16_t offset)
{
    if (offset > 4095) offset = 4095;
    current_offset = offset;
    if (is_running) SignalGen_GenerateWaveTable();
}

void SignalGen_Start(void)
{
    is_running = 1;
    if (current_wave_type == WAVE_DC)
    {
        /* 直流直接输出固定值 */
        DAC1_SetValue(current_offset);
    }
    else
    {
        /* 交流波形使用DMA循环输出（待实现定时器+DMA配置） */
        DAC1_SetValue(wave_table[0]); /* 临时输出 */
    }
}

void SignalGen_Stop(void)
{
    is_running = 0;
    HAL_DAC_Stop(&hdac1, DAC_CHANNEL_1);
}