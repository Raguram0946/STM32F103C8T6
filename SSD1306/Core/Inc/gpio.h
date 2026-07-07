#ifndef GPIO_H
#define GPIO_H

#include "stm32f1xx.h"

void gpio_init(void);

void cs_low(void);

void cs_high(void);

#endif
