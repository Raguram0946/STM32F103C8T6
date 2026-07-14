#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#define OLED_RST   2
#define OLED_DC    3
#define OLED_CS    4
void GPIO_Init(void);
void GPIO_SET(uint8_t pin);
void GPIO_CLEAR(uint8_t pin);

#endif
