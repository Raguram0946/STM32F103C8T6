#include "gpio.h"


void gpio_init(void)
{

    // Enable GPIOA clock
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;



    GPIOA->CRL &= ~(0xF << 16);

    GPIOA->CRL |= (0x3 << 16);


    // CS idle high

    GPIOA->BSRR = (1 << 4);

}



void cs_low(void)
{
    GPIOA->BRR = (1 << 4);
}



void cs_high(void)
{
    GPIOA->BSRR = (1 << 4);
}
