#include "spi.h"


void spi_init(void)
{

    // Enable GPIOA clock

    RCC->APB2ENR |= (1<<2);


    // Enable SPI1 clock

    RCC->APB2ENR |= (1<<12);



    /*
       PA5 = SCK
       PA7 = MOSI
    */


    // PA5

    GPIOA->CRL &= ~(0xF<<20);

    GPIOA->CRL |= (0xB<<20);



    // PA7

    GPIOA->CRL &= ~(0xF<<28);

    GPIOA->CRL |= (0xB<<28);



    // Reset SPI configuration

    SPI1->CR1 = 0;



    // Master mode

    SPI1->CR1 |= (1<<2);



    // Baud rate /16

    SPI1->CR1 |= (1<<4);



    // Enable SPI

    SPI1->CR1 |= (1<<6);

}



void spi_write(unsigned char data)
{

    while(!(SPI1->SR & (1<<1)));   // TXE


    SPI1->DR = data;


    while(!(SPI1->SR & (1<<0)));   // RXNE


    unsigned char dummy;

    dummy = SPI1->DR;

}
