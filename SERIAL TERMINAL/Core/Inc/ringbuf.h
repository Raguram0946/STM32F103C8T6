/*
 * ringbuf.h
 *
 *  Created on: Jul 2, 2026
 *      Author: PCB 18
 */

#ifndef INC_RINGBUF_H_
#define INC_RINGBUF_H_

#ifndef UART_BUFFER_H
#define UART_BUFFER_H

#include "stm32f1xx.h"
#include <stdint.h>

#define RX_BUFFER_SIZE    256

extern volatile uint8_t rxBuffer[RX_BUFFER_SIZE];
extern volatile uint16_t rxHead;
extern volatile uint16_t rxTail;

/* Buffer Functions */

uint8_t UART_Available(void);
uint8_t UART_Read(void);
void UART_Flush(void);

#endif

#endif /* INC_RINGBUF_H_ */
