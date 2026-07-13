#include "spi.h"

#define RCC_APB2ENR   (*(volatile uint32_t *)0x40021018)
#define SPI1_CR1      (*(volatile uint32_t *)0x40013000)
#define SPI1_SR       (*(volatile uint32_t *)0x40013008)
#define SPI1_DR       (*(volatile uint32_t *)0x4001300C)

void SPI_Init(void)
{
    // Enable SPI1 clock
    RCC_APB2ENR |= (1 << 12);

    // Reset CR1
    SPI1_CR1 = 0;

    // Master
    SPI1_CR1 |= (1 << 2);

    // Baud Rate = fPCLK/16
    SPI1_CR1 |= (3 << 3);

    // CPOL = 0
    SPI1_CR1 &= ~(1 << 1);

    // CPHA = 0
    SPI1_CR1 &= ~(1 << 0);

    // Software NSS
    SPI1_CR1 |= (1 << 9);

    // Internal NSS High
    SPI1_CR1 |= (1 << 8);

    // MSB First
    SPI1_CR1 &= ~(1 << 7);

    // 8-bit
    SPI1_CR1 &= ~(1 << 11);

    // Enable SPI
    SPI1_CR1 |= (1 << 6);
}

void SPI_Write(uint8_t data)
{
	// Wait until transmit buffer is empty
	    while(!(SPI1_SR & (1 << 1)));   // TXE

	    // Write data
	    *(volatile uint8_t *)&SPI1_DR = data;

	    // Wait until a byte has been received
	    while(!(SPI1_SR & (1 << 0)));   // RXNE

	    // Read DR to clear RXNE
	    volatile uint8_t dummy = *(volatile uint8_t *)&SPI1_DR;
	    (void)dummy;

	    // Wait until SPI is no longer busy
	    while(SPI1_SR & (1 << 7));      // BSY   // BSY
}
