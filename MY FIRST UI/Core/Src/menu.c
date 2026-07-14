/*
 * menu.c
 *
 *  Created on: Jul 14, 2026
 *      Author: ragur
 */

#include "menu.h"
#include "ssd1306.h"

/*----------------------------------
    Menu Callbacks
----------------------------------*/

static void UART_Menu(void);
static void GPIO_Menu(void);
static void I2C_Menu(void);
static void SPI_Menu(void);

/*----------------------------------
    Menu Table
----------------------------------*/

MENU_ITEM MainMenu[] =
{
    {"UART", UART_Menu},
    {"GPIO", GPIO_Menu},
    {"I2C" , I2C_Menu},
    {"SPI" , SPI_Menu},
};

#define MENU_ITEMS  (sizeof(MainMenu)/sizeof(MainMenu[0]))
#define MENU_VISIBLE 4

/*----------------------------------
    Menu State
----------------------------------*/

static uint8_t selected = 0;
static uint8_t top = 0;

/*----------------------------------
    Init
----------------------------------*/

void Menu_Init(void)
{
    selected = 0;
    top = 0;
}

/*----------------------------------
    Draw
----------------------------------*/

void Menu_Draw(void)
{
    OLED_BufferClear();

    for(uint8_t i=0;i<MENU_VISIBLE;i++)
    {
        uint8_t item = top + i;

        if(item >= MENU_ITEMS)
            break;

        if(item == selected)
        {
        	OLED_FillRectangle(0,
        	                   i * 16,
        	                   127,
        	                   i * 16 + 12,
        	                   1);

            OLED_DrawStringColor(5,
                                 i*16+2,
                                 MainMenu[item].text,
                                 0);
        }
        else
        {
            OLED_DrawStringColor(5,
                                 i*16+2,
                                 MainMenu[item].text,
                                 1);
        }
    }

    OLED_Update();
}

/*----------------------------------
    Up
----------------------------------*/

void Menu_Up(void)
{
    if(selected == 0)
        return;

    selected--;

    if(selected < top)
        top--;
}

/*----------------------------------
    Down
----------------------------------*/

void Menu_Down(void)
{
    if(selected >= MENU_ITEMS-1)
        return;

    selected++;

    if(selected >= top + MENU_VISIBLE)
        top++;
}

/*----------------------------------
    OK
----------------------------------*/

void Menu_Select(void)
{
    MainMenu[selected].callback();
}

/*----------------------------------
    Callbacks
----------------------------------*/

static void UART_Menu(void)
{
    OLED_BufferClear();

    OLED_DrawStringColor(20,25,"UART MENU",1);

    OLED_Update();
}

static void GPIO_Menu(void)
{
    OLED_BufferClear();

    OLED_DrawStringColor(20,25,"GPIO MENU",1);

    OLED_Update();
}

static void I2C_Menu(void)
{
    OLED_BufferClear();

    OLED_DrawStringColor(20,25,"I2C MENU",1);

    OLED_Update();
}

static void SPI_Menu(void)
{
    OLED_BufferClear();

    OLED_DrawStringColor(20,25,"SPI MENU",1);

    OLED_Update();
}
