#include "spi.h"


void spi_init(void)
{

    /*
       Enable clocks

       GPIOA
       SPI1
    */


    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;



    /*
       PA5 SCK
       PA7 MOSI

       Alternate function push pull
    */


    GPIOA->CRL &= ~(0xF << 20);
    GPIOA->CRL |=  (0xB << 20);


    GPIOA->CRL &= ~(0xF << 28);
    GPIOA->CRL |=  (0xB << 28);






    SPI1->CR1 = 0;


    SPI1->CR1 |= SPI_CR1_MSTR;


    // baudrate /16

    SPI1->CR1 |= SPI_CR1_BR_1;



    // Enable SPI

    SPI1->CR1 |= SPI_CR1_SPE;

}



void spi_write(uint8_t data)
{

    while(!(SPI1->SR & SPI_SR_TXE));


    SPI1->DR = data;


    while(!(SPI1->SR & SPI_SR_RXNE));


    volatile uint8_t temp;

    temp = SPI1->DR;

}
