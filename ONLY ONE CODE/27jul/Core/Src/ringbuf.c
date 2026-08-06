/*
 * ringbuf.c
 *
 *  Created on: Jul 28, 2026
 *      Author: PCB 18
 */

/*
 * ringbuf.c
 *
 *  Created on: Jul 2, 2026
 *      Author: PCB 18
 */


#include <ringbuf.h>

volatile uint8_t rxBuffer[RX_BUFFER_SIZE];

volatile uint16_t rxHead = 0;
volatile uint16_t rxTail = 0;


uint8_t UART_Available(void)
{
    return (rxHead != rxTail);
}

uint8_t UART_Read(void)
{
    uint8_t data = rxBuffer[rxTail];

    rxTail = (rxTail + 1) % RX_BUFFER_SIZE;

    return data;
}

void UART_Flush(void)
{
    rxHead = 0;
    rxTail = 0;
}

