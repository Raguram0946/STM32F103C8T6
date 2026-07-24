#include "gpio.h"
#include "spi.h"
#include "ssd1306.h"
#include "button.h"
#include "menu.h"
#include "terminal.h"
#include "usart.h"

int main(void)
{
    /* Hardware Initialization */
    GPIO_Init();
    SPI_Init();
    OLED_Init();
    TIM_Init();
    /* Clear OLED */
    OLED_BufferClear();
    OLED_Update();

    /* Button/Menu Initialization */
    Button_Init();
    Menu_Init();

    /* ================= Menu ================= */

    while(1)
    {
        Menu_Draw();

        if(Button_GetEvent(BUTTON_UP))
        {
            Menu_Up();
        }

        if(Button_GetEvent(BUTTON_DOWN))
        {
            Menu_Down();
        }

        if(Button_GetEvent(BUTTON_OK))
        {
            break;
        }
    }

    /* ================= UART ================= */

    USART1_Init(Menu_GetBaud());

    OLED_BufferClear();
    OLED_Update();

    /* ================= Terminal ================= */

    terminal_init();

    while(1)
    {
        terminal_task();

        terminal_render();

        OLED_Update();
    }
}
