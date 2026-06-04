/* usart.h */
#ifndef __USART_H
#define __USART_H

#include "stm32g4xx.h"

#define USART_BUFFER_SIZE 256

extern UART_HandleTypeDef huart2;

void MX_USART2_UART_Init(void);
void USART2_SendByte(uint8_t data);
void USART2_SendData(uint8_t *data, uint16_t len);
uint8_t USART2_GetByte(void);
uint8_t USART2_DataAvailable(void);

#endif /* __USART_H */