/*
 * button.c
 *
 *  Created on: Jul 14, 2026
 *      Author: PCB 18
 */
#include "button.h"
#include "tim.h"

/*---------------------------------------
    Private Variables
---------------------------------------*/

static volatile BUTTON_EVENT_t ButtonEvent[BUTTON_COUNT];

static volatile BUTTON_t PendingButton;

/*---------------------------------------
    Forward Declaration
---------------------------------------*/

static void Button_Debounce(void);

/*---------------------------------------
    Button Init
---------------------------------------*/

void Button_Init(void)
{
    /* Enable GPIOA + AFIO */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    /* PA0 PA1 PA2 Input Pull-up */

    GPIOA->CRL &= ~(
            (0xF << 0) |
            (0xF << 4) |
            (0xF << 8));

    GPIOA->CRL |=
            (0x8 << 0) |
            (0x8 << 4) |
            (0x8 << 8);

    /* Pull-up */

    GPIOA->ODR |=
            (1<<0) |
            (1<<1) |
            (1<<2);

    /* EXTI Source = Port A */

    AFIO->EXTICR[0] = 0;

    /* Falling edge */

    EXTI->FTSR |=
            (1<<0) |
            (1<<1) |
            (1<<2);

    EXTI->RTSR &= ~(
            (1<<0) |
            (1<<1) |
            (1<<2));

    /* Clear pending */

    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<2);

    /* Enable EXTI */

    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<2);

    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI2_IRQn);
}
/*---------------------------------------
    Start Debounce
---------------------------------------*/

static void Button_StartDebounce(BUTTON_t button)
{
    PendingButton = button;

    /* Disable all button interrupts */
    EXTI->IMR &= ~(
            (1<<0) |
            (1<<1) |
            (1<<2));

    /* Start 20ms timer */
    TIM_Start(20, Button_Debounce);
}
void EXTI0_IRQHandler(void)
{
    if(EXTI->PR & (1<<0))
    {
        EXTI->PR = (1<<0);

        Button_StartDebounce(BUTTON_UP);
    }
}
void EXTI1_IRQHandler(void)
{
    if(EXTI->PR & (1<<1))
    {
        EXTI->PR = (1<<1);

        Button_StartDebounce(BUTTON_DOWN);
    }
}
void EXTI2_IRQHandler(void)
{
    if(EXTI->PR & (1<<2))
    {
        EXTI->PR = (1<<2);

        Button_StartDebounce(BUTTON_OK);
    }
}
/*---------------------------------------
    Debounce Callback
---------------------------------------*/

static void Button_Debounce(void)
{
    switch(PendingButton)
    {
        case BUTTON_UP:

            if((GPIOA->IDR & (1<<0)) == 0)
            {
                ButtonEvent[BUTTON_UP] = BUTTON_EVENT_PRESS;
            }

            break;

        case BUTTON_DOWN:

            if((GPIOA->IDR & (1<<1)) == 0)
            {
                ButtonEvent[BUTTON_DOWN] = BUTTON_EVENT_PRESS;
            }

            break;

        case BUTTON_OK:

            if((GPIOA->IDR & (1<<2)) == 0)
            {
                ButtonEvent[BUTTON_OK] = BUTTON_EVENT_PRESS;
            }

            break;

        default:
            break;
    }

    /* Clear all pending EXTI flags */

    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<2);

    /* Enable interrupts again */

    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<2);
}
BUTTON_EVENT_t Button_GetEvent(BUTTON_t button)
{
    BUTTON_EVENT_t event;

    event = ButtonEvent[button];

    ButtonEvent[button] = BUTTON_EVENT_NONE;

    return event;
}
