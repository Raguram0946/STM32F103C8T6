/*
 * usart.h
 *
 *  Created on: Jul 2, 2026
 *      Author: PCB 18
 */

#ifndef INC_USART_H_
#define INC_USART_H_
#ifndef USART_H
#define USART_H

#include "stm32f1xx.h"

void USART1_Init(uint32_t baud);
void USART1_SendChar(uint8_t ch);
void USART1_SendString(char *str);

#endif


#endif /* INC_USART_H_ */
