#include "gpio.h"

#define RCC_APB2ENR    (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRL      (*(volatile uint32_t *)0x40010800)
#define GPIOA_ODR      (*(volatile uint32_t *)0x4001080C)

void GPIO_Init(void)
{
    /* Enable GPIOA Clock */
    RCC_APB2ENR |= (1 << 2);

    /*
        PA2 -> OLED_RST
        PA3 -> OLED_DC
        PA4 -> OLED_CS
        PA5 -> SPI1_SCK
        PA7 -> SPI1_MOSI
    */

    GPIOA_CRL &= ~(
            (0xF << 8)  |
            (0xF << 12) |
            (0xF << 16) |
            (0xF << 20) |
            (0xF << 28));

    GPIOA_CRL |=
            (0x3 << 8)  |   // PA2 Output Push-Pull
            (0x3 << 12) |   // PA3 Output Push-Pull
            (0x3 << 16) |   // PA4 Output Push-Pull
            (0xB << 20) |   // PA5 AF Push-Pull
            (0xB << 28);    // PA7 AF Push-Pull

    /* Default States */

    GPIO_SET(OLED_CS);
    GPIO_SET(OLED_RST);
    GPIO_CLEAR(OLED_DC);
}

void GPIO_SET(uint8_t pin)
{
    GPIOA_ODR |= (1 << pin);
}

void GPIO_CLEAR(uint8_t pin)
{
    GPIOA_ODR &= ~(1 << pin);
}
