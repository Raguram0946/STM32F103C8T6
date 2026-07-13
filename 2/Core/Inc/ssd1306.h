#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

#define SSD1306_WIDTH   128
#define SSD1306_HEIGHT   64

extern uint8_t OLED_Buffer[1024];

void oled_clear();
void oled_draw(uint8_t x,uint8_t y,uint8_t color);
void OLED_Command(uint8_t cmd);
void OLED_Data(uint8_t data);
void OLED_Init(void);
void OLED_Update(void);
void OLED_DrawChar(uint8_t x,
                   uint8_t y,
                   char c);

void OLED_DrawCharColor(uint8_t x,
                        uint8_t y,
                        char c,
                        uint8_t color);

void OLED_DrawString(uint8_t x,
                     uint8_t y,
                     char *str);

void OLED_DrawStringColor(uint8_t x,
                          uint8_t y,
                          char *str,
                          uint8_t color);

void OLED_DrawHLine(uint8_t x1,
                    uint8_t x2,
                    uint8_t y,
                    uint8_t color);

void OLED_DrawVLine(uint8_t x,
                    uint8_t y1,
                    uint8_t y2,
                    uint8_t color);

void OLED_DrawRectangle(uint8_t x1,
                        uint8_t y1,
                        uint8_t x2,
                        uint8_t y2,
                        uint8_t color);

void OLED_FillRectangle(uint8_t x1,
                        uint8_t y1,
                        uint8_t x2,
                        uint8_t y2,
                        uint8_t color);

#endif
