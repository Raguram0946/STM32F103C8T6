/*
 * led.h
 *
 *  Created on: Jul 2, 2026
 *      Author: PCB 18
 */

#ifndef INC_LED_H_
#define INC_LED_H_

#ifndef LED_H
#define LED_H

#include "stm32f1xx.h"
#include <stdint.h>

void LED_Init(void);
void led_tx_blink(void);

#endif

#endif /* INC_LED_H_ */
