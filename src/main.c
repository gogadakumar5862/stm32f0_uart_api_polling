#include <stdint.h>

#include "stm32f0xx.h"
#include "stm32f0xx_gpio_driver.h"
#include "stm32f0xx_rcc_driver.h"
#include "stm32f0xx_usart_driver.h"

void USART1_GPIOInit(void);
void delay(void);

int main(void)
{
    /* 1. Initialize GPIO pins for USART1 (PA9 = TX, PA10 = RX) */
    USART1_GPIOInit();

    /* 2. Configure USART1 parameters */
    USART_Handle_t usart1Handle;
    usart1Handle.pUSARTx = USART1;

    usart1Handle.USART_Config.USART_Baud = 115200;
    usart1Handle.USART_Config.USART_Mode = 1;           // TX + RX
    usart1Handle.USART_Config.USART_WordLength = 8;
    usart1Handle.USART_Config.USART_ParityControl = 0;  // No parity
    usart1Handle.USART_Config.USART_NoOfStopBits = 1;
    usart1Handle.USART_Config.USART_HWFlowControl = 0;  // Disabled

    USART_Init(&usart1Handle);

    uint8_t msg[] = "Hello from STM32F051 (Polling USART1)!\r\n";

    while (1)
    {
        USART_SendData(&usart1Handle, msg, sizeof(msg)-1);
        delay();
    }
}

/* GPIO configuration for PA9(TX) and PA10(RX) */
void USART1_GPIOInit(void)
{
    GPIO_PinConfig_t gpioInit;

    // Enable GPIOA clock
    RCC_PClkControl_GPIO(GPIOA, ENABLE);

    // PA9 TX
    gpioInit.GPIO_PinNumber = 9;
    gpioInit.GPIO_PinMode = 2;      // AF mode
    gpioInit.GPIO_PinSpeed = 3;
    gpioInit.GPIO_PinPuPd = 0;
    GPIO_Init(GPIOA, &gpioInit);
    GPIO_SetAltFunction(GPIOA, 9, 1);  // AF1 for USART1

    // PA10 RX
    gpioInit.GPIO_PinNumber = 10;
    gpioInit.GPIO_PinMode = 2;      // AF mode
    gpioInit.GPIO_PinSpeed = 3;
    gpioInit.GPIO_PinPuPd = 0;
    GPIO_Init(GPIOA, &gpioInit);
    GPIO_SetAltFunction(GPIOA, 10, 1); // AF1 for USART1
}

void delay(void)
{
    for (volatile uint32_t i = 0; i < 300000; i++);
}


