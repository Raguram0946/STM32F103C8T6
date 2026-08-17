/*
 * usart.c
 *
 *  Created on: Aug 17, 2026
 *      Author: PCB 18
 */


/*
 * usart.c
 *
 *  Created on: Jul 2, 2026
 *      Author: PCB 18
 */


#include <ringbuf.h>
#include "usart.h"

void USART1_Init(uint32_t baud)
{
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    /* PA9 = TX (AF Push Pull, 50MHz) */
    GPIOA->CRH &= ~(0xF << 4);
    GPIOA->CRH |=  (0xB << 4);

    /* PA10 = RX (Floating Input) */
    GPIOA->CRH &= ~(0xF << 8);
    GPIOA->CRH |=  (0x4 << 8);

    USART1->BRR = SystemCoreClock / baud;

    USART1->CR1 =
        USART_CR1_TE |
        USART_CR1_RE |
        USART_CR1_RXNEIE |
        USART_CR1_UE;

    NVIC_EnableIRQ(USART1_IRQn);
}

void USART1_SendChar(uint8_t ch)
{
    while (!(USART1->SR & USART_SR_TXE));

    USART1->DR = ch;
}

void USART1_SendString(char *str)
{
    while (*str)
    {
        USART1_SendChar(*str++);
    }
}

void USART1_IRQHandler(void)
{
    if (USART1->SR & USART_SR_RXNE)
    {
        uint8_t data = USART1->DR;

        uint16_t next = (rxHead + 1) % RX_BUFFER_SIZE;

        if (next != rxTail)
        {
            rxBuffer[rxHead] = data;
            rxHead = next;
        }

        /* If full, the received byte is discarded. */
    }
}
