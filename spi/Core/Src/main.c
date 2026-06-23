#include <stdint.h>

/******** RCC ********/
#define RCC_APB2ENR (*(volatile uint32_t*)0x40021018)
#define RCC_APB1ENR (*(volatile uint32_t*)0x4002101C)

/******** GPIOA ********/
#define GPIOA_CRL   (*(volatile uint32_t*)0x40010800)
#define GPIOA_ODR   (*(volatile uint32_t*)0x4001080C)

/******** GPIOB ********/
#define GPIOB_CRL   (*(volatile uint32_t*)0x40010C00)

/******** SPI1 ********/
#define SPI1_CR1    (*(volatile uint32_t*)0x40013000)
#define SPI1_SR     (*(volatile uint32_t*)0x40013008)
#define SPI1_DR     (*(volatile uint32_t*)0x4001300C)

/******** I2C1 ********/
#define I2C1_CR1    (*(volatile uint32_t*)0x40005400)
#define I2C1_CR2    (*(volatile uint32_t*)0x40005404)
#define I2C1_DR     (*(volatile uint32_t*)0x40005410)
#define I2C1_SR1    (*(volatile uint32_t*)0x40005414)
#define I2C1_SR2    (*(volatile uint32_t*)0x40005418)
#define I2C1_CCR    (*(volatile uint32_t*)0x4000541C)
#define I2C1_TRISE  (*(volatile uint32_t*)0x40005420)

void delay(int d)
{
    while(d--);
}

void spi_send(uint8_t data)
{
    while(!(SPI1_SR & (1<<1)));
    SPI1_DR = data;
    while(SPI1_SR & (1<<7));
}

void oled_cmd(uint8_t c)
{
    GPIOA_ODR &= ~(1<<3);   // DC=0
    GPIOA_ODR &= ~(1<<4);   // CS=0
    spi_send(c);
    GPIOA_ODR |= (1<<4);
}

void oled_data(uint8_t d)
{
    GPIOA_ODR |= (1<<3);    // DC=1
    GPIOA_ODR &= ~(1<<4);
    spi_send(d);
    GPIOA_ODR |= (1<<4);
}

void oled_init()
{
    GPIOA_ODR &= ~(1<<2);
    delay(10000);
    GPIOA_ODR |= (1<<2);

    oled_cmd(0xAE);
    oled_cmd(0xA6);
    oled_cmd(0x20);
    oled_cmd(0x00);
    oled_cmd(0xAF);
}

uint8_t bmp280_read_id()
{
    uint8_t id;

    I2C1_CR1 |= (1<<8);                 // START
    while(!(I2C1_SR1 & 1));

    I2C1_DR = 0xEC;                     // BMP280 write
    while(!(I2C1_SR1 & 2));
    (void)I2C1_SR2;

    I2C1_DR = 0xD0;                     // ID register
    while(!(I2C1_SR1 & (1<<7)));

    I2C1_CR1 |= (1<<8);                 // RESTART
    while(!(I2C1_SR1 & 1));

    I2C1_DR = 0xED;                     // BMP280 read
    while(!(I2C1_SR1 & 2));
    (void)I2C1_SR2;

    while(!(I2C1_SR1 & (1<<6)));
    id = I2C1_DR;

    I2C1_CR1 |= (1<<9);                 // STOP

    return id;
}

int main()
{
    RCC_APB2ENR |= (1<<2)|(1<<3)|(1<<12); // GPIOA GPIOB SPI1
    RCC_APB1ENR |= (1<<21);               // I2C1

    /* PA5=SCK PA7=MOSI */
    GPIOA_CRL = 0xB0B00000;

    /* PA2 RES PA3 DC PA4 CS */
    GPIOA_CRL |= 0x00333000;

    /* PB6 SCL PB7 SDA AF OD */
    GPIOB_CRL &= ~0xFF000000;
    GPIOB_CRL |=  0xFF000000;

    /* SPI1 */
    SPI1_CR1 = (1<<2)|(1<<1)|(1<<6);

    /* I2C1 */
    I2C1_CR2 = 8;
    I2C1_CCR = 40;
    I2C1_TRISE = 9;
    I2C1_CR1 |= 1;

    oled_init();

    uint8_t id = bmp280_read_id();

    oled_data(id);      // display raw byte

    while(1);
}
