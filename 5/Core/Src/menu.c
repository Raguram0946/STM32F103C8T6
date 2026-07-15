/*
 * menu.c
 *
 *  Created on: Jul 15, 2026
 *      Author: PCB 18
 */
#include "menu.h"
#include "ssd1306.h"

static const char *baudText[MENU_ITEMS] =
{
    "9600",
    "19200",
    "38400",
    "57600",
    "115200"
};

static const uint32_t baudValue[MENU_ITEMS] =
{
    9600,
    19200,
    38400,
    57600,
    115200
};

static uint8_t selected = 0;

void Menu_Init(void)
{
    selected = 0;
}

void Menu_Up(void)
{
    if(selected > 0)
    {
        selected--;
    }
}

void Menu_Down(void)
{
    if(selected < (MENU_ITEMS - 1))
    {
        selected++;
    }
}

uint32_t Menu_GetBaud(void)
{
    return baudValue[selected];
}

void Menu_Draw(void)
{
    OLED_BufferClear();

    OLED_DrawString(0,0,"UART TERMINAL");

    for(uint8_t i=0;i<MENU_ITEMS;i++)
    {
        if(i == selected)
        {
            OLED_DrawChar(0,(i+1)*8,'I');
        }
        else
        {
            OLED_DrawChar(0,(i+1)*8,' ');
        }

        OLED_DrawString(12,(i+1)*8,(char *)baudText[i]);
    }
// ends  at here


    OLED_Update();
}

