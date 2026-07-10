#include "tim.h"
#include <stdint.h>


/* Registers */
#define RCC_APB2ENR    (*(volatile uint32_t *)0x40021018)
#define GPIOC_CRH      (*(volatile uint32_t *)0x40011004)
#define GPIOC_ODR      (*(volatile uint32_t *)0x4001100C)

/* Callback function */
void LED_Toggle(void)
{
    GPIOC_ODR ^= (1 << 13);

    /* Restart timer for another 1000 ms */
    TIM_Start(TIMER3, 1000, LED_Toggle);
}

int main(void)
{
    /* Enable GPIOC clock */
    RCC_APB2ENR |= (1 << 4);

    /* PC13 Output Push-Pull 2MHz */
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |=  (0x2 << 20);

    /* LED OFF (Blue Pill LED is active LOW) */
    GPIOC_ODR |= (1 << 13);

    /* Initialize TIM2 */


    /* Start first timer */
    LED_Toggle();

    while (1)
    {
        /* Main loop does nothing.
           Timer interrupt calls LED_Toggle() every second. */
    }
}
