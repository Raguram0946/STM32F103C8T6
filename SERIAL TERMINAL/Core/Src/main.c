#include "ringbuf.h"
#include "usart.h"
#include "led.h"

int main(void)
{


    USART1_Init(9600);
    LED_Init();
    led_tx_blink();
    while (1)
    {
        while (UART_Available())
        {
            uint8_t c = UART_Read();

            USART1_SendChar(c);
            led_tx_blink();// Echo received character
        }
    }
}
