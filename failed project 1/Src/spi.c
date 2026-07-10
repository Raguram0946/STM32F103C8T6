/*=========================================================
    spi.c
    STM32F103C8T6
    SPI1 Register Level Driver
=========================================================*/

#include <spi.h>

void spi_init(void)
{
    /* Enable clocks */
    RCC->APB2ENR |= (1<<2);      // GPIOA
    RCC->APB2ENR |= (1<<12);     // SPI1

    /*-----------------------------------------
        PA5 -> SCK  (AF Push-Pull 50MHz)
        PA7 -> MOSI (AF Push-Pull 50MHz)
    ------------------------------------------*/

    GPIOA->CRL &= ~(0xF << 20);
    GPIOA->CRL |=  (0xB << 20);

    GPIOA->CRL &= ~(0xF << 28);
    GPIOA->CRL |=  (0xB << 28);

    /* Reset SPI configuration */
    SPI1->CR1 = 0;

    /* Master */
    SPI1->CR1 |= (1<<2);

    /* Baud rate = PCLK/16 */
    SPI1->CR1 |= (1<<4);

    /* Software slave management */
    SPI1->CR1 |= (1<<9);     // SSM
    SPI1->CR1 |= (1<<8);     // SSI

    /* CPOL = 0 */
    SPI1->CR1 &= ~(1<<1);

    /* CPHA = 0 */
    SPI1->CR1 &= ~(1<<0);

    /* MSB First */
    SPI1->CR1 &= ~(1<<7);

    /* 8-bit mode */
    SPI1->CR1 &= ~(1<<11);

    /* Enable SPI */
    SPI1->CR1 |= (1<<6);
}

void spi_write(uint8_t data)
{
    while(!(SPI1->SR & (1<<1)));      // TXE

    SPI1->DR = data;

    while(SPI1->SR & (1<<7));         // Wait until not busy

    while(SPI1->SR & (1<<0))
    {
        volatile uint8_t dummy = SPI1->DR;
        (void)dummy;
    }
}
