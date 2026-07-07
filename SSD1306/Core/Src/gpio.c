#include "gpio.h"


void gpio_init(void)
{

    // Enable GPIOA clock
    RCC->APB2ENR |= (1<<2);



    // PA4 output push pull 50MHz

    GPIOA->CRL &= ~(0xF << 16);

    GPIOA->CRL |= (0x3 << 16);



    // CS idle HIGH

    GPIOA->BSRR = (1<<4);

}



void cs_low(void)
{
    GPIOA->BRR = (1<<4);
}



void cs_high(void)
{
    GPIOA->BSRR = (1<<4);
}
