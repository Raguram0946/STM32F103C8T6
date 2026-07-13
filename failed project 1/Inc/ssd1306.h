/*=========================================================
    ssd1306.h
    STM32F103C8T6
    SSD1306 SPI Driver
    128x64 OLED
=========================================================*/

#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

/*================ OLED Size ================*/

#define OLED_WIDTH     128
#define OLED_HEIGHT     64

/*================ GPIO =====================*/
/* PA4 = CS
   PA5 = SCK
   PA7 = MOSI
   PA2 = RES
   PA3 = DC
*/

#define OLED_CS_LOW()     (GPIOA_ODR &= ~(1<<4))
#define OLED_CS_HIGH()    (GPIOA_ODR |=  (1<<4))

#define OLED_DC_CMD()     (GPIOA_ODR &= ~(1<<3))
#define OLED_DC_DATA()    (GPIOA_ODR |=  (1<<3))

#define OLED_RST_LOW()    (GPIOA_ODR &= ~(1<<2))
#define OLED_RST_HIGH()   (GPIOA_ODR |=  (1<<2))

/*================ Display Buffer =================*/

extern uint8_t OLED_Buffer[1024];

/*================ Low Level =================*/

void OLED_Command(uint8_t cmd);
void OLED_Data(uint8_t data);

/*================ Driver =================*/

void OLED_Init(void);
void OLED_Clear(void);
void OLED_Update(void);

/*================ Pixel =================*/

void OLED_DrawPixel(uint8_t x,
                    uint8_t y,
                    uint8_t color);

/*================ Lines =================*/

void OLED_DrawLine(uint8_t x0,
                   uint8_t y0,
                   uint8_t x1,
                   uint8_t y1);

/*================ Rectangles =================*/

void OLED_DrawRect(uint8_t x,
                   uint8_t y,
                   uint8_t w,
                   uint8_t h);

void OLED_FillRect(uint8_t x,
                   uint8_t y,
                   uint8_t w,
                   uint8_t h);

/*================ Text =================*/

void OLED_DrawChar(uint8_t x,
                   uint8_t y,
                   char c);

void OLED_Print(uint8_t x,
                uint8_t y,
                const char *str);

/*================ Bitmaps =================*/

void OLED_DrawBitmap(uint8_t x,
                     uint8_t y,
                     uint8_t w,
                     uint8_t h,
                     const uint8_t *bmp);

#endif
SSD1306_Clear();

void  SSD1306_SetCursor(uint8_t x, uint8_t y);
void  SSD1306_WriteString(const char *str);

void SSD1306_WriteChar(char ch);
void SSD1306_DrawLine(uint8_t x1, uint8_t y1,
        uint8_t x2, uint8_t y2);
