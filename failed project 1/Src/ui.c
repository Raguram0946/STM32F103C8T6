#include "ui.h"
#include "ssd1306.h"

UI_Screen currentScreen = SCREEN_MENU;

/* Current menu selection */
static uint8_t menuIndex = 0;

/* Menu strings */
static const char *menuItems[] =
{
    "Start Terminal",
    "Baud Rate",
    "About"
};

#define MENU_COUNT 3

/*------------------------------------------------*/

void UI_Init(void)
{
    menuIndex = 0;
    currentScreen = SCREEN_MENU;
}

/*------------------------------------------------*/

static void DrawMainMenu(void)
{
    SSD1306_Clear();

    SSD1306_SetCursor(18,0);
    SSD1306_WriteString("SERIAL TERMINAL");

    SSD1306_DrawLine(0,10,127,10);

    for(uint8_t i=0;i<MENU_COUNT;i++)
    {
        SSD1306_SetCursor(0,16+(i*12));

        if(i==menuIndex)
            SSD1306_WriteChar('>');

        else
            SSD1306_WriteChar(' ');

        SSD1306_WriteString(menuItems[i]);
    }

    SSD1306_UpdateScreen();
}

/*------------------------------------------------*/

void UI_Update(void)
{
	switch(currentScreen)
	{
	    case SCREEN_MENU:

	        DrawMainMenu();

	        break;

	    case SCREEN_BAUD:

	        DrawBaudMenu();

	        break;

	    case SCREEN_TERMINAL:

	        while(UART_Available())
	        {
	            Terminal_AddChar(UART_Read());
	        }

	        Terminal_Draw();

	        break;

	    case SCREEN_ABOUT:

	        break;
	}
}

/*------------------------------------------------*/

void UI_ButtonUp(void)
{
    switch(currentScreen)
    {
        case SCREEN_MENU:

            if(menuIndex>0)
                menuIndex--;

            break;

        case SCREEN_BAUD:

            if(baudIndex>0)
                baudIndex--;

            break;

        default:

            break;
    }
}

/*------------------------------------------------*/
void UI_ButtonDown(void)
{
    switch(currentScreen)
    {
        case SCREEN_MENU:

            if(menuIndex<MENU_COUNT-1)
                menuIndex++;

            break;

        case SCREEN_BAUD:

            if(baudIndex<BAUD_COUNT-1)
                baudIndex++;

            break;

        default:

            break;
    }
}

/*------------------------------------------------*/
void UI_ButtonOK(void)
{
    switch(currentScreen)
    {
        case SCREEN_MENU:

            switch(menuIndex)
            {
                case 0:

                    currentScreen=SCREEN_TERMINAL;
                    break;

                case 1:

                    currentScreen=SCREEN_BAUD;
                    break;

                case 2:

                    currentScreen=SCREEN_ABOUT;
                    break;
            }

            break;

        case SCREEN_BAUD:

            USART1_Init(baudTable[baudIndex]);

            currentScreen=SCREEN_MENU;

            break;

        default:

            break;
    }
}
/*------------------------------------------------*/
void UI_ButtonBack(void)
{
    switch(currentScreen)
    {
        case SCREEN_BAUD:

            currentScreen=SCREEN_MENU;

            break;

        case SCREEN_TERMINAL:

            currentScreen=SCREEN_MENU;

            break;

        case SCREEN_ABOUT:

            currentScreen=SCREEN_MENU;

            break;

        default:

            break;
    }
}
#include "usart.h"

static const uint32_t baudTable[] =
{
    9600,
    19200,
    38400,
    57600,
    115200
};

#define BAUD_COUNT 5

static uint8_t baudIndex = 0;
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

        if(i==baudIndex)
            SSD1306_WriteChar('>');
        else
            SSD1306_WriteChar(' ');

        sprintf(str,"%lu",baudTable[i]);

        SSD1306_WriteString(str);
    }

    SSD1306_UpdateScreen();
}
