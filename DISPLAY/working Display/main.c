/*=========================================================
  STM32F103C8T6 (Blue Pill)
  SSD1306 SPI 128x64
  PURE REGISTER LEVEL
  Fill Entire Display White

  Connections

  OLED      Blue Pill
  --------------------
  VCC  ->   3.3V
  GND  ->   GND
  SCK  ->   PA5
  MOSI ->   PA7
  CS   ->   PA4
  DC   ->   PA3
  RES  ->   PA2
=========================================================*/

#include <stdint.h>

/* RCC */
#define RCC_APB2ENR (*(volatile uint32_t*)0x40021018)

/* GPIOA */
#define GPIOA_CRL   (*(volatile uint32_t*)0x40010800)
#define GPIOA_CRH   (*(volatile uint32_t*)0x40010804)
#define GPIOA_ODR   (*(volatile uint32_t*)0x4001080C)

/* SPI1 */
#define SPI1_CR1    (*(volatile uint32_t*)0x40013000)
#define SPI1_SR     (*(volatile uint32_t*)0x40013008)
#define SPI1_DR     (*(volatile uint32_t*)0x4001300C)

/************ PIN DEFINITIONS ************/
#define CS_LOW()    GPIOA_ODR &= ~(1<<4)
#define CS_HIGH()   GPIOA_ODR |=  (1<<4)

#define DC_LOW()    GPIOA_ODR &= ~(1<<3)
#define DC_HIGH()   GPIOA_ODR |=  (1<<3)

#define RES_LOW()   GPIOA_ODR &= ~(1<<2)
#define RES_HIGH()  GPIOA_ODR |=  (1<<2)

/************ DELAY ************/
void delay(uint32_t d)
{
    while(d--)
    {
        for(volatile uint32_t i=0;i<8;i++);
    }
}

/************ SPI SEND ************/
void SPI_Send(uint8_t data)
{
    while(!(SPI1_SR & (1<<1)));

    *(volatile uint8_t *)&SPI1_DR = data;

    while(SPI1_SR & (1<<7));
}

/************ OLED COMMAND ************/
void OLED_Command(uint8_t cmd)
{
    DC_LOW();
    CS_LOW();

    SPI_Send(cmd);

    CS_HIGH();
}

/************ OLED DATA ************/
void OLED_Data(uint8_t data)
{
    DC_HIGH();
    CS_LOW();

    SPI_Send(data);

    CS_HIGH();
}

/************ GPIO INIT ************/
/************ GPIO INIT ************/
void GPIO_Init()
{
    RCC_APB2ENR |= (1<<2);      // GPIOA Clock
    RCC_APB2ENR |= (1<<12);     // SPI1 Clock

    // Clear PA2, PA3, PA4, PA5, PA7 configuration
    GPIOA_CRL &= ~(
        (0xF << (2*4)) |
        (0xF << (3*4)) |
        (0xF << (4*4)) |
        (0xF << (5*4)) |
        (0xF << (7*4))
    );

    // PA2 = RES  Output Push-Pull 50MHz
    GPIOA_CRL |= (0x3 << (2*4));

    // PA3 = DC   Output Push-Pull 50MHz
    GPIOA_CRL |= (0x3 << (3*4));

    // PA4 = CS   Output Push-Pull 50MHz
    GPIOA_CRL |= (0x3 << (4*4));

    // PA5 = SCK  AF Push-Pull 50MHz
    GPIOA_CRL |= (0xB << (5*4));

    // PA7 = MOSI AF Push-Pull 50MHz
    GPIOA_CRL |= (0xB << (7*4));

    CS_HIGH();
    DC_HIGH();
    RES_HIGH();
}
/************ TEST PATTERN (128x64) ************/
void OLED_TestPattern(void)
{
    uint16_t i;

    // Set column address
    OLED_Command(0x21);
    OLED_Command(0);
    OLED_Command(127);

    // Set page address (0-7 for 128x64)
    OLED_Command(0x22);
    OLED_Command(0);
    OLED_Command(7);

    DC_HIGH();
    CS_LOW();

    // Fill entire 128x64 display (1024 bytes)
    for(i = 0; i < 1024; i++)
    {
        if(i & 1)
            SPI_Send(0xFF);
        else
            SPI_Send(0x00);
    }

    CS_HIGH();

}
void OLED_Clear(void)
    {
        uint16_t i;

        OLED_Command(0x21);
        OLED_Command(0);
        OLED_Command(127);

        OLED_Command(0x22);
        OLED_Command(0);
        OLED_Command(7);

        DC_HIGH();
        CS_LOW();

        for(i = 0; i < 1024; i++)
        {
            SPI_Send(0x00);
        }

        CS_HIGH();
}
/************ SPI INIT ************/
void SPI_Init()
{
    SPI1_CR1 = 0;

    SPI1_CR1 |= (1<<2);      // Master
    SPI1_CR1 |= (1<<9);      // SSM
    SPI1_CR1 |= (1<<8);      // SSI

    SPI1_CR1 &= ~(1<<1);     // CPOL = 0
    SPI1_CR1 &= ~(1<<0);     // CPHA = 0

    SPI1_CR1 |= (0x7 << 3);  // Baud = PCLK/256 (slow for testing)

    SPI1_CR1 |= (1<<6);      // SPI Enable
}
/************ OLED INIT ************/
void OLED_Hello(void)
{
    const uint8_t hello[][5] =
    {
        {0x7F,0x08,0x08,0x08,0x7F}, // H
        {0x7F,0x49,0x49,0x49,0x41}, // E
        {0x7F,0x40,0x40,0x40,0x40}, // L
        {0x7F,0x40,0x40,0x40,0x40}, // L
        {0x3E,0x41,0x41,0x41,0x3E}  // O
    };

    uint8_t i, j;

    // Center position (approx.)
    OLED_Command(0x21);      // Column address
    OLED_Command(49);        // Start column
    OLED_Command(79);        // End column

    OLED_Command(0x22);      // Page address
    OLED_Command(3);         // Middle page
    OLED_Command(3);

    DC_HIGH();
    CS_LOW();

    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 5; j++)
            SPI_Send(hello[i][j]);

        SPI_Send(0x00);   // Space between letters
    }

    CS_HIGH();
}
void OLED_Init()
{
	RES_LOW();
	delay(10000);
	RES_HIGH();
	delay(10000);

    OLED_Command(0xAE);

    OLED_Command(0xD5);
    OLED_Command(0x80);

    OLED_Command(0xA8);
    OLED_Command(0x3F);

    OLED_Command(0xD3);
    OLED_Command(0x00);

    OLED_Command(0x40);

    OLED_Command(0x8D);
    OLED_Command(0x14);

    OLED_Command(0x20);
    OLED_Command(0x00);

    OLED_Command(0xA1);

    OLED_Command(0xC8);

    OLED_Command(0xDA);
    OLED_Command(0x12);

    OLED_Command(0x81);
    OLED_Command(0xCF);

    OLED_Command(0xD9);
    OLED_Command(0xF1);

    OLED_Command(0xDB);
    OLED_Command(0x40);

    OLED_Command(0xA4);

    OLED_Command(0xA6);

    OLED_Command(0xAF);
}

/************ FILL WHITE ************/
void OLED_White()
{
    uint16_t i;

    OLED_Command(0x21);      // Column Address
    OLED_Command(0);
    OLED_Command(127);

    OLED_Command(0x22);      // Page Address
    OLED_Command(0);
    OLED_Command(7);

    DC_HIGH();
    CS_LOW();

    for(i=0;i<1024;i++)
    {
        SPI_Send(0xFF);
    }

    CS_HIGH();
}

/************ MAIN ************/
/*
int main(void)
{
    GPIO_Init();
    SPI_Init();
    OLED_Init();


    while(1){
    	OLED_White();
    }
}*/
uint8_t OLED_Buffer[1024];

void oled_draw(uint8_t x,uint8_t y,uint8_t color){
	if(x>=128 || y>=64){
		return;
	}
	uint16_t index = (y/8)*128+x;
	uint8_t bit = y%8;
	if(color){
	OLED_Buffer[index] |= (1<<bit);
	}
	else{
		OLED_Buffer[index] &= ~(1<<bit);
	}
}/*
int main(void)
{
    // Initialize hardware
    GPIO_Init();
    SPI_Init();

    // Initialize OLED
    OLED_Init();

    // Clear software buffer
    OLED_Clear();
    OLED_Hello();


    // Copy buffer to OLED


    while(1)
    {

        // Nothing here
    }
}*/
void OLED_Update(void)
{
    uint16_t i;

    OLED_Command(0x21);      // Column address
    OLED_Command(0);
    OLED_Command(127);

    OLED_Command(0x22);      // Page address
    OLED_Command(0);
    OLED_Command(7);

    DC_HIGH();
    CS_LOW();

    for(i = 0; i < 1024; i++)
    {
        SPI_Send(OLED_Buffer[i]);
    }

    CS_HIGH();
}
void OLED_BufferClear(void)
{
    uint16_t i;

    for(i = 0; i < 1024; i++)
        OLED_Buffer[i] = 0;
}

int main(void)
{
    GPIO_Init();
    SPI_Init();
    OLED_Init();

    OLED_Clear();         // Clear OLED RAM
    //OLED_BufferClear();   // Clear software buffer

    oled_draw(0,0,1);
    oled_draw(127,0,1);
    oled_draw(0,63,1);
    oled_draw(127,63,1);
    oled_draw(64,32,1);

    OLED_Update();        // Send buffer to OLED

    while(1)
    {
    }
}
