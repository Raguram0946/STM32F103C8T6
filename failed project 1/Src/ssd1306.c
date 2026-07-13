/*=========================================================
    ssd1306.c
=========================================================*/

#include <spi.h>
#include "ssd1306.h"
#include "font.h"
#include "stdlib.h"

#define GPIOA_CRL      (*(volatile uint32_t *)0x40010800)
#define GPIOA_CRH      (*(volatile uint32_t *)0x40010804)
#define GPIOA_ODR      (*(volatile uint32_t *)0x4001080C)
#define RCC_APB2ENR    (*(volatile uint32_t *)0x40021018)

/*-------------------------------------------------------
    Display Buffer
-------------------------------------------------------*/

uint8_t OLED_Buffer[1024];

/*-------------------------------------------------------
    Delay
-------------------------------------------------------*/

static void delay(volatile uint32_t t)
{
    while(t--);
}

/*-------------------------------------------------------
    GPIO Init
-------------------------------------------------------*/

static void OLED_GPIO_Init(void)
{
    RCC_APB2ENR |= (1<<2);

    /* PA2 RESET */

    GPIOA_CRL &= ~(0xF<<8);
    GPIOA_CRL |=  (0x3<<8);

    /* PA3 DC */

    GPIOA_CRL &= ~(0xF<<12);
    GPIOA_CRL |=  (0x3<<12);

    /* PA4 CS */

    GPIOA_CRL &= ~(0xF<<16);
    GPIOA_CRL |=  (0x3<<16);

    OLED_CS_HIGH();
    OLED_DC_DATA();
    OLED_RST_HIGH();
}

/*-------------------------------------------------------
    Reset OLED
-------------------------------------------------------*/

static void OLED_Reset(void)
{
    OLED_RST_LOW();
    delay(50000);

    OLED_RST_HIGH();
    delay(50000);
}

/*-------------------------------------------------------
    Send Command
-------------------------------------------------------*/

void OLED_Command(uint8_t cmd)
{
    OLED_CS_LOW();

    OLED_DC_CMD();

    spi_write(cmd);

    OLED_CS_HIGH();
}

/*-------------------------------------------------------
    Send Data
-------------------------------------------------------*/

void OLED_Data(uint8_t data)
{
    OLED_CS_LOW();

    OLED_DC_DATA();

    spi_write(data);

    OLED_CS_HIGH();
}
/*-------------------------------------------------------
    Initialize SSD1306
-------------------------------------------------------*/

void OLED_Init(void)
{
    uint16_t i;

    OLED_GPIO_Init();

    spi_init();

    OLED_Reset();

    OLED_Command(0xAE);      // Display OFF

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

    OLED_Command(0xAF);      // Display ON

    for(i = 0; i < 1024; i++)
        OLED_Buffer[i] = 0;

    OLED_Update();
}

/*-------------------------------------------------------
    Clear Display Buffer
-------------------------------------------------------*/

void OLED_Clear(void)
{
    uint16_t i;

    for(i = 0; i < 1024; i++)
    {
        OLED_Buffer[i] = 0x00;
    }
}

/*-------------------------------------------------------
    Update Display
-------------------------------------------------------*/

void OLED_Update(void)
{
    uint8_t page;
    uint8_t col;

    for(page = 0; page < 8; page++)
    {
        OLED_Command(0xB0 | page);

        OLED_Command(0x00);

        OLED_Command(0x10);

        OLED_CS_LOW();

        OLED_DC_DATA();

        for(col = 0; col < 128; col++)
        {
            spi_write(OLED_Buffer[page * 128 + col]);
        }

        OLED_CS_HIGH();
    }
}
/*-------------------------------------------------------
    Draw Pixel
-------------------------------------------------------*/

void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color)
{
    uint16_t index;

    if(x >= OLED_WIDTH)  return;
    if(y >= OLED_HEIGHT) return;

    index = x + (y / 8) * OLED_WIDTH;

    if(color)
    {
        OLED_Buffer[index] |= (1 << (y & 7));
    }
    else
    {
        OLED_Buffer[index] &= ~(1 << (y & 7));
    }
}

/*-------------------------------------------------------
    Horizontal Line
-------------------------------------------------------*/

void OLED_DrawHLine(uint8_t x,
                    uint8_t y,
                    uint8_t length,
                    uint8_t color)
{
    uint8_t i;

    for(i = 0; i < length; i++)
    {
        OLED_DrawPixel(x + i, y, color);
    }
}

/*-------------------------------------------------------
    Vertical Line
-------------------------------------------------------*/

void OLED_DrawVLine(uint8_t x,
                    uint8_t y,
                    uint8_t length,
                    uint8_t color)
{
    uint8_t i;

    for(i = 0; i < length; i++)
    {
        OLED_DrawPixel(x, y + i, color);
    }
}

/*-------------------------------------------------------
    Rectangle
-------------------------------------------------------*/

void OLED_DrawRect(uint8_t x,
                   uint8_t y,
                   uint8_t w,
                   uint8_t h)
{
    OLED_DrawHLine(x, y, w, 1);

    OLED_DrawHLine(x, y + h - 1, w, 1);

    OLED_DrawVLine(x, y, h, 1);

    OLED_DrawVLine(x + w - 1, y, h, 1);
}

/*-------------------------------------------------------
    Filled Rectangle
-------------------------------------------------------*/

void OLED_FillRect(uint8_t x,
                   uint8_t y,
                   uint8_t w,
                   uint8_t h)
{
    uint8_t i;

    for(i = 0; i < h; i++)
    {
        OLED_DrawHLine(x, y + i, w, 1);
    }
}
/*=========================================================
    Compatibility Functions
=========================================================*/

static uint8_t CursorX = 0;
static uint8_t CursorY = 0;

void SSD1306_Clear(void)
{
    OLED_Clear();
}

void SSD1306_UpdateScreen(void)
{
    OLED_Update();
}

void SSD1306_SetCursor(uint8_t x, uint8_t y)
{
    CursorX = x;
    CursorY = y;
}

void SSD1306_DrawLine(uint8_t x1, uint8_t y1,
                      uint8_t x2, uint8_t y2)
{
    int dx = abs(x2 - x1);
    int sx = x1 < x2 ? 1 : -1;

    int dy = -abs(y2 - y1);
    int sy = y1 < y2 ? 1 : -1;

    int err = dx + dy;

    while (1)
    {
        OLED_DrawPixel(x1, y1, 1);

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;

        if (e2 >= dy)
        {
            err += dy;
            x1 += sx;
        }

        if (e2 <= dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

void SSD1306_WriteChar(char ch)
{
    uint8_t i, j;
    uint8_t index;

    /* Numbers 0-9 */
    if(ch >= '0' && ch <= '9')
    {
        index = ch - '0';
    }
    /* Uppercase A-Z */
    else if(ch >= 'A' && ch <= 'Z')
    {
        index = 10 + (ch - 'A');
    }
    else
    {
        /* Unsupported character: draw blank */
        CursorX += 6;
        return;
    }

    for(i = 0; i < 5; i++)
    {
        uint8_t line = Font5x7[index][i];

        for(j = 0; j < 7; j++)
        {
            if(line & (1 << j))
                OLED_DrawPixel(CursorX + i, CursorY + j, 1);
            else
                OLED_DrawPixel(CursorX + i, CursorY + j, 0);
        }
    }

    /* One blank column between characters */
    for(j = 0; j < 7; j++)
    {
        OLED_DrawPixel(CursorX + 5, CursorY + j, 0);
    }

    CursorX += 6;
}
void SSD1306_WriteString(const char *str)
{
    while(*str)
    {
        SSD1306_WriteChar(*str++);
    }
}
