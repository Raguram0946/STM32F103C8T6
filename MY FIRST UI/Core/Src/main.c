#include "gpio.h"
#include "spi.h"
#include "ssd1306.h"
#include "button.h"
#include "tim.h"
#include "menu.h"

int main(void)
{
    /*-------------------------
      Hardware Initialization
    -------------------------*/

    GPIO_Init();

    SPI_Init();

    TIM_Init();

    Button_Init();

    OLED_Init();

    /*-------------------------
      OS Startup
    -------------------------*/

    OLED_BufferClear();

    Menu_Init();

    Menu_Draw();

    /*-------------------------
      Main Loop
    -------------------------*/

    while(1)
    {
        /* UP */

        if(Button_GetEvent(BUTTON_UP))
        {
            Menu_Up();

            Menu_Draw();
        }

        /* DOWN */

        if(Button_GetEvent(BUTTON_DOWN))
        {
            Menu_Down();

            Menu_Draw();
        }

        /* OK */

        if(Button_GetEvent(BUTTON_OK))
        {
            Menu_Select();

            Menu_Draw();
        }
    }
}
