#ifndef STM32F0XX_H
#define STM32F0XX_H


#include "stm32f051x8.h" // your uploaded CMSIS device header. See file reference. 


/* Generic helper macros */
#define ENABLE 1
#define DISABLE 0


/* RCC peripheral clock control macros (APIs in RCC driver will use these) */
#define USART1_PCLK_EN() (RCC->APB2ENR |= (1U << 14)) /* USART1EN bit pos in APB2ENR for F0 */
#define USART2_PCLK_EN() (RCC->APB1ENR |= (1U << 17)) /* USART2EN pos in APB1ENR */
#define GPIOA_PCLK_EN() (RCC->AHBENR |= (1U << 17)) /* GPIOAEN bit pos in AHBENR */


#endif // STM32F0XX_H

