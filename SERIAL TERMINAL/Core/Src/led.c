#include "led.h"

// Keep track of how long the LED has been on
volatile uint32_t led_off_timer = 0;

void LED_Init(void)
{
    /* Enable GPIOC clock */
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    /* PC13 Output Push-Pull 2MHz */
    GPIOC->CRH &= ~(0xF << 20);
    GPIOC->CRH |=  (0x2 << 20);

    /* LED OFF initially (PC13 is active LOW) */
    GPIOC->BSRR = GPIO_BSRR_BS13;

    /* Re-enable your TIM2 config from your original code to get 1ms ticks */
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    TIM2->PSC = 7999;
    TIM2->ARR = 0;
    TIM2->DIER |= TIM_DIER_UIE;
    TIM2->CR1  |= TIM_CR1_CEN;
    NVIC_EnableIRQ(TIM2_IRQn);
}

// Turn the LED ON instantly without stalling the CPU
void led_tx_blink(void)
{
    GPIOC->BRR = GPIO_BSRR_BR13; // Turn LED ON
    led_off_timer = 1000;          // Keep it on for 20 ms
}

// Background timer handler handles turning it off
void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF)
    {
        TIM2->SR &= ~TIM_SR_UIF;

        if (led_off_timer > 0)
        {
            led_off_timer--;
            if (led_off_timer == 0)
            {
                GPIOC->BSRR = GPIO_BSRR_BS13; // Turn LED OFF after 20ms
            }
        }
    }
}
