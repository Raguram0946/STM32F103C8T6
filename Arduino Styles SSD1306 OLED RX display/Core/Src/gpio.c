#include "gpio.h"

#define RCC_APB2ENR    (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRL      (*(volatile uint32_t *)0x40010800)
#define GPIOA_ODR (*(volatile uint32_t *)0x4001080C)

void GPIO_Init(void)
{
	GPIO_SET(OLED_CS);
	GPIO_SET(OLED_RST);
	GPIO_CLEAR(OLED_DC);
    // Enable GPIOA clock
    RCC_APB2ENR |= (1 << 2);
    GPIOA_CRL &= ~((0xF<<8)|(0xF<<12)|(0xF<<16)|(0xF<<20)|(0xF<<28));
    GPIOA_CRL |= (0x3<<8)|(0x3<<12)|(0x3<<16)|(0xB<<20)|(0xB<<28);


    // Configure PA2, PA3, PA4, PA5 and PA7
}
void GPIO_SET(uint8_t pin){
	GPIOA_ODR |= (1<<pin);
}
void GPIO_CLEAR(uint8_t pin){
	GPIOA_ODR &= ~(1<<pin);
}
