#include "ssd1306.h"
#include "button.h"
#include "menu.h"
#include "terminal.h"
#include "usart.h"

int main(void)
{
    OLED_Init();

    Button_Init();

    Menu_Init();

    /* ---------- Menu ---------- */

    while(1)
    {
        Menu_Draw();

        if(Button_Up())
        {
            Menu_Up();
        }

        if(Button_Down())
        {
            Menu_Down();
        }

        if(Button_Ok())
        {
            break;
        }
    }

    /* ---------- UART ---------- */

    USART1_Init(Menu_GetBaud());

    oled_clear();

    /* ---------- Terminal ---------- */

    Terminal_Init();

    while(1)
    {
        Terminal_Task();

        Terminal_Render();

        OLED_Update();
    }
}