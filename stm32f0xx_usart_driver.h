#ifndef STM32F0XX_USART_DRIVER_H
#define STM32F0XX_USART_DRIVER_H


#include "stm32f0xx.h"
#include <stdint.h>


/* Configuration structure */
typedef struct {
	uint32_t USART_Baud;
	uint8_t USART_Mode; /* TX/RX */
	uint8_t USART_WordLength; /* 8 or 9 */
	uint8_t USART_ParityControl; /* 0 none, 1 even, 2 odd */
	uint8_t USART_NoOfStopBits; /* 1 or 2 */
	uint8_t USART_HWFlowControl; /* disabled for polling-only */
} USART_Config_t;


/* Handle structure */
typedef struct {
	USART_TypeDef *pUSARTx;
	USART_Config_t USART_Config;
} USART_Handle_t;


/* Clock control */
void USART_PeriClockControl(USART_TypeDef *pUSARTx, uint8_t EnOrDi);


/* Init/DeInit */
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_TypeDef *pUSARTx);


/* Data send/receive (polling) */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);


/* Flags */
uint8_t USART_GetFlagStatus(USART_TypeDef *pUSARTx, uint32_t FlagName);


/* Flags names */
#define USART_FLAG_TXE (1U << 7)
#define USART_FLAG_TC (1U << 6)
#define USART_FLAG_RXNE (1U << 5)


#endif // STM32F0XX_USART_DRIVER_H

