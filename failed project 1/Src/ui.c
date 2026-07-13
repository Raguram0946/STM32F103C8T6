#include "ui.h"
#include "ssd1306.h"
#include "usart.h"
#include <stdio.h>

UI_Screen currentScreen = SCREEN_MENU;

static uint8_t menuIndex = 0;
static uint8_t baudIndex = 0;
static uint8_t screenRefresh = 1;

static const char *menuItems[] =
{
    "Start Terminal",
    "Baud Rate",
    "About"
};

static const uint32_t baudTable[] =
{
    9600,
    19200,
    38400,
    57600,
    115200
};

#define MENU_COUNT 3
#define BAUD_COUNT 5

static void DrawMainMenu(void);
static void DrawBaudMenu(void);
static void DrawAboutScreen(void);

void UI_Init(void)
{
    menuIndex = 0;
    baudIndex = 0;
    currentScreen = SCREEN_MENU;
    screenRefresh = 1;
}

void UI_Update(void)
{
    switch(currentScreen)
    {
        case SCREEN_MENU:
            if(screenRefresh)
            {
                DrawMainMenu();
                screenRefresh = 0;
            }
            break;

        case SCREEN_BAUD:
            if(screenRefresh)
            {
                DrawBaudMenu();
                screenRefresh = 0;
            }
            break;

        case SCREEN_TERMINAL:
            while(UART_Available())
                Terminal_AddChar(UART_Read());

            Terminal_Draw();      // Terminal_Draw() should call SSD1306_UpdateScreen()
            break;

        case SCREEN_ABOUT:
            if(screenRefresh)
            {
                DrawAboutScreen();
                screenRefresh = 0;
            }
            break;
    }
}

void UI_ButtonUp(void)
{
    if(currentScreen == SCREEN_MENU && menuIndex > 0)
    {
        menuIndex--;
        screenRefresh = 1;
    }

    if(currentScreen == SCREEN_BAUD && baudIndex > 0)
    {
        baudIndex--;
        screenRefresh = 1;
    }
}

void UI_ButtonDown(void)
{
    if(currentScreen == SCREEN_MENU && menuIndex < MENU_COUNT-1)
    {
        menuIndex++;
        screenRefresh = 1;
    }

    if(currentScreen == SCREEN_BAUD && baudIndex < BAUD_COUNT-1)
    {
        baudIndex++;
        screenRefresh = 1;
    }
}

void UI_ButtonOK(void)
{
    if(currentScreen == SCREEN_MENU)
    {
        if(menuIndex == 0) currentScreen = SCREEN_TERMINAL;
        else if(menuIndex == 1) currentScreen = SCREEN_BAUD;
        else if(menuIndex == 2) currentScreen = SCREEN_ABOUT;

        screenRefresh = 1;
    }
    else if(currentScreen == SCREEN_BAUD)
    {
        USART1_Init(baudTable[baudIndex]);
        currentScreen = SCREEN_MENU;
        screenRefresh = 1;
    }
}

void UI_ButtonBack(void)
{
    if(currentScreen != SCREEN_MENU)
    {
        currentScreen = SCREEN_MENU;
        screenRefresh = 1;
    }
}

static void DrawMainMenu(void)
{
    SSD1306_Clear();

    SSD1306_SetCursor(18,0);
    SSD1306_WriteString("SERIAL TERMINAL");

    SSD1306_DrawLine(0,10,127,10);

    for(uint8_t i=0;i<MENU_COUNT;i++)
    {
        SSD1306_SetCursor(0,16+i*12);
        SSD1306_WriteChar((i==menuIndex)?'>':' ');
        SSD1306_WriteString(menuItems[i]);
    }

    SSD1306_UpdateScreen();
}

static void DrawBaudMenu(void)
{
    char str[16];

    SSD1306_Clear();

    SSD1306_SetCursor(30,0);
    SSD1306_WriteString("BAUD RATE");

    SSD1306_DrawLine(0,10,127,10);

    for(uint8_t i=0;i<BAUD_COUNT;i++)
    {
        SSD1306_SetCursor(0,16+i*10);
        SSD1306_WriteChar((i==baudIndex)?'>':' ');
        sprintf(str,"%lu",(unsigned long)baudTable[i]);
        SSD1306_WriteString(str);
    }

    SSD1306_UpdateScreen();
}

static void DrawAboutScreen(void)
{
    SSD1306_Clear();

    SSD1306_SetCursor(35,0);
    SSD1306_WriteString("ABOUT");

    SSD1306_DrawLine(0,10,127,10);

    SSD1306_SetCursor(10,24);
    SSD1306_WriteString("Blue Pill");

    SSD1306_SetCursor(10,38);
    SSD1306_WriteString("Serial Terminal");

    SSD1306_UpdateScreen();
}
