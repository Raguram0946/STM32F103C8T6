#include<button.h>
#include "stm32f1xx.h"
void delay(void)
{
    for(volatile uint32_t i = 0; i < 500000; i++);
}
int main(void)
{
    // PC13 LED

    TIM_Init();

    Button_Init();
    RCC->APB2ENR |= (1 << 4);
    GPIOC->CRH &= ~(0xF << 20);   // Clear CNF13 and MODE13
       GPIOC->CRH |=  (0x2 << 20);   // MODE13 = 10 (2MHz), CNF13 = 00 (Push-Pull)

       /* LED OFF initially */
       GPIOC->ODR |= (1 << 13);
    while(1)
    {
        if(Button_GetEvent(BUTTON_UP))
        {
            GPIOC->ODR ^= (1<<13);

            delay();
        }

        if(Button_GetEvent(BUTTON_DOWN))
        {
            GPIOC->ODR ^= (1<<13);

            delay();
        }

        if(Button_GetEvent(BUTTON_OK))
        {
            GPIOC->ODR ^= (1<<13);

            delay();
        }
    }
}
