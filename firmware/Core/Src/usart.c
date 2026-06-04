/* usart.c */
#include "usart.h"

UART_HandleTypeDef huart2;
static uint8_t rx_byte;
static uint8_t rx_buffer[USART_BUFFER_SIZE];
static volatile uint16_t rx_index = 0;
static volatile uint8_t rx_complete = 0;

void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart2) != HAL_OK)
        Error_Handler();
    
    /* 启动中断接收（单字节） */
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

void USART2_SendByte(uint8_t data)
{
    HAL_UART_Transmit(&huart2, &data, 1, HAL_MAX_DELAY);
}

void USART2_SendData(uint8_t *data, uint16_t len)
{
    HAL_UART_Transmit(&huart2, data, len, HAL_MAX_DELAY);
}

uint8_t USART2_GetByte(void)
{
    return rx_byte;
}

uint8_t USART2_DataAvailable(void)
{
    return rx_complete;
}

/* 中断回调 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        rx_buffer[rx_index++] = rx_byte;
        if (rx_index >= USART_BUFFER_SIZE)
            rx_index = 0;
        rx_complete = 1;
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}