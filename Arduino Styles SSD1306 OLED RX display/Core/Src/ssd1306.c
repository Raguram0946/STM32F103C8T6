/*
 * ssd1306.c
 *
 *  Created on: Jul 10, 2026
 *      Author: ragur
 */
#include<ssd1306.h>
#include<gpio.h>
#include<font.h>

uint8_t OLED_Buffer[1024];

void oled_clear(){

	for(uint16_t i=0;i<1024;i++ ){
		OLED_Buffer[i]=0x00;
	}


}
void OLED_BufferClear(void)
{
    for(uint16_t i = 0; i < 1024; i++)
    {
        OLED_Buffer[i] = 0x00;
    }
}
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
}
void OLED_Command(uint8_t cmd)
	{
	    GPIO_CLEAR(OLED_DC);
	    GPIO_CLEAR(OLED_CS);

	    SPI_Write(cmd);

	    GPIO_SET(OLED_CS);
	}
void OLED_Data(uint8_t data){

	GPIO_SET(OLED_DC);
    GPIO_CLEAR(OLED_CS);

	SPI_Write(data);

	GPIO_SET(OLED_CS);

}
void OLED_Init(void)
{
	GPIO_SET(OLED_CS);
	GPIO_SET(OLED_RST);
	GPIO_CLEAR(OLED_DC);
    // Hardware Reset
    GPIO_CLEAR(OLED_RST);

    for(volatile uint32_t i = 0; i < 200000; i++);

    GPIO_SET(OLED_RST);

    for(volatile uint32_t i = 0; i < 200000; i++);

    // Display OFF
    OLED_Command(0xAE);

    // Set Display Clock Divide Ratio / Oscillator Frequency
    OLED_Command(0xD5);
    OLED_Command(0x80);

    // Set Multiplex Ratio (1 to 64)
    OLED_Command(0xA8);
    OLED_Command(0x3F);

    // Set Display Offset
    OLED_Command(0xD3);
    OLED_Command(0x00);

    // Set Display Start Line = 0
    OLED_Command(0x40);

    // Charge Pump
    OLED_Command(0x8D);
    OLED_Command(0x14);

    // Memory Addressing Mode
    OLED_Command(0x20);
    OLED_Command(0x00);      // Horizontal Addressing Mode

    // Segment Re-map
    OLED_Command(0xA1);

    // COM Output Scan Direction
    OLED_Command(0xC8);

    // COM Pins Hardware Configuration
    OLED_Command(0xDA);
    OLED_Command(0x12);

    // Contrast Control
    OLED_Command(0x81);
    OLED_Command(0xCF);

    // Pre-charge Period
    OLED_Command(0xD9);
    OLED_Command(0xF1);

    // VCOMH Deselect Level
    OLED_Command(0xDB);
    OLED_Command(0x40);

    // Resume to RAM Content Display
    OLED_Command(0xA4);

    // Normal Display (not inverted)
    OLED_Command(0xA6);

    // Entire Display ON Resume
    OLED_Command(0xA5);
    OLED_Command(0xA4);

    // Deactivate Scroll
    OLED_Command(0x2E);

    // Display ON
    OLED_Command(0xAF);
}

void OLED_Update(void)
{
    for(uint8_t page = 0; page < 8; page++)
    {
        OLED_Command(0xB0 + page);

        OLED_Command(0x00);

        OLED_Command(0x10);

        for(uint8_t col = 0; col < 128; col++)
        {
            OLED_Data(OLED_Buffer[page * 128 + col]);
        }
    }
}/*=========================================================
    Draw Character
=========================================================*/
void OLED_DrawCharColor(uint8_t x,
                        uint8_t y,
                        char c,
                        uint8_t color)
{
    uint8_t index;

    if(c == ' ')
        index = 0;
    else if(c >= '0' && c <= '9')
        index = 1 + (c - '0');
    else if(c >= 'A' && c <= 'Z')
        index = 11 + (c - 'A');
    else if(c >= 'a' && c <= 'z')
        index = 37 + (c - 'a');
    else
        return;

    for(uint8_t col = 0; col < 5; col++)
    {
        uint8_t column = Font5x7[index][col];

        for(uint8_t bit = 0; bit < 8; bit++)
        {
            if(column & (1 << bit))
            {
                oled_draw(x + col, y + bit, color);
            }
            else
            {
                oled_draw(x + col, y + bit, !color);
            }
        }
    }
}

/*=========================================================
    Draw Character (White)
=========================================================*/
void OLED_DrawChar(uint8_t x,
                   uint8_t y,
                   char c)
{
    OLED_DrawCharColor(x, y, c, 1);
}

/*=========================================================
    Draw String
=========================================================*/
void OLED_DrawStringColor(uint8_t x,
                          uint8_t y,
                          char *str,
                          uint8_t color)
{
    while(*str)
    {
        OLED_DrawCharColor(x, y, *str, color);

        x += 6;

        str++;
    }
}

/*=========================================================
    Draw String (White)
=========================================================*/
void OLED_DrawString(uint8_t x,
                     uint8_t y,
                     char *str)
{
    OLED_DrawStringColor(x, y, str, 1);
}

/*=========================================================
    Horizontal Line
=========================================================*/
void OLED_DrawHLine(uint8_t x1,
                    uint8_t x2,
                    uint8_t y,
                    uint8_t color)
{
    for(uint8_t x = x1; x <= x2; x++)
    {
        oled_draw(x, y, color);
    }
}

/*=========================================================
    Vertical Line
=========================================================*/
void OLED_DrawVLine(uint8_t x,
                    uint8_t y1,
                    uint8_t y2,
                    uint8_t color)
{
    for(uint8_t y = y1; y <= y2; y++)
    {
        oled_draw(x, y, color);
    }
}

/*=========================================================
    Rectangle
=========================================================*/
void OLED_DrawRectangle(uint8_t x1,
                        uint8_t y1,
                        uint8_t x2,
                        uint8_t y2,
                        uint8_t color)
{
    OLED_DrawHLine(x1, x2, y1, color);
    OLED_DrawHLine(x1, x2, y2, color);

    OLED_DrawVLine(x1, y1, y2, color);
    OLED_DrawVLine(x2, y1, y2, color);
}

/*=========================================================
    Filled Rectangle
=========================================================*/
void OLED_FillRectangle(uint8_t x1,
                        uint8_t y1,
                        uint8_t x2,
                        uint8_t y2,
                        uint8_t color)
{
    for(uint8_t y = y1; y <= y2; y++)
    {
        OLED_DrawHLine(x1, x2, y, color);
    }
}
