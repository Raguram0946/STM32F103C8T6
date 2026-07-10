#include <ringbuf.h>
#include "stm32f1xx.h"

#include "ssd1306.h"
#include "usart.h"
#include "terminal.h"

int main(void)
{
    /* Initialize OLED */
    OLED_Init();

    /* Initialize Terminal */
    Terminal_Init();

    /* Initialize USART */
    USART1_Init(9600);

    while (1)
    {
        /* Read every received character */
        while (UART_Available())
        {
            char c = UART_Read();

            Terminal_AddChar(c);
        }

        /* Refresh OLED */
        Terminal_Draw();
    }
}
