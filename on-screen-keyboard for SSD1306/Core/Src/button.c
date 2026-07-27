/*
 * button.c
 *
 *  Created on: Jul 27, 2026
 *      Author: PCB 18
 */


#include "button.h"
#include "tim.h"

/*==================================================
    Private Variables
==================================================*/

static volatile BUTTON_EVENT_t ButtonEvent[BUTTON_COUNT];
static volatile BUTTON_t PendingButton;

/*==================================================
    Forward Declaration
==================================================*/

static void Button_Debounce(void);
static void Button_StartDebounce(BUTTON_t button);

/*==================================================
    Button Init
==================================================*/

void Button_Init(void)
{
    /* Enable GPIOA and AFIO */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    /*
        PA0 = OK
        PA1 = DOWN
        PA6 = UP
    */

    GPIOA->CRL &= ~(
            (0xF << 0)  |
            (0xF << 4)  |
            (0xF << 24));

    GPIOA->CRL |=
            (0x8 << 0)  |
            (0x8 << 4)  |
            (0x8 << 24);

    /* Internal Pull-up */

    GPIOA->ODR |=
            (1<<0) |
            (1<<1) |
            (1<<6);

    /* EXTI Source = Port A */

    AFIO->EXTICR[0] &= ~(
            AFIO_EXTICR1_EXTI0 |
            AFIO_EXTICR1_EXTI1);

    AFIO->EXTICR[1] &= ~(AFIO_EXTICR2_EXTI6);

    /* Falling Edge */

    EXTI->FTSR |=
            (1<<0) |
            (1<<1) |
            (1<<6);

    EXTI->RTSR &= ~(
            (1<<0) |
            (1<<1) |
            (1<<6));

    /* Clear Pending */

    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<6);

    /* Enable Interrupt */

    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<6);

    /* NVIC */

    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}

/*==================================================
    Start Debounce
==================================================*/

static void Button_StartDebounce(BUTTON_t button)
{
    PendingButton = button;

    EXTI->IMR &= ~(
            (1<<0) |
            (1<<1) |
            (1<<6));

    TIM_Start(20, Button_Debounce);
}

/*==================================================
    EXTI Interrupts
==================================================*/

void EXTI0_IRQHandler(void)
{
    if(EXTI->PR & (1<<0))
    {
        EXTI->PR = (1<<0);

        Button_StartDebounce(BUTTON_OK);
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

void EXTI9_5_IRQHandler(void)
{
    if(EXTI->PR & (1<<6))
    {
        EXTI->PR = (1<<6);

        Button_StartDebounce(BUTTON_UP);
    }
}

/*==================================================
    Debounce Callback
==================================================*/

static void Button_Debounce(void)
{
    switch(PendingButton)
    {
        case BUTTON_UP:

            if((GPIOA->IDR & (1<<6)) == 0)
            {
                ButtonEvent[BUTTON_UP] =
                        BUTTON_EVENT_PRESS;
            }

            break;

        case BUTTON_DOWN:

            if((GPIOA->IDR & (1<<1)) == 0)
            {
                ButtonEvent[BUTTON_DOWN] =
                        BUTTON_EVENT_PRESS;
            }

            break;

        case BUTTON_OK:

            if((GPIOA->IDR & (1<<0)) == 0)
            {
                ButtonEvent[BUTTON_OK] =
                        BUTTON_EVENT_PRESS;
            }

            break;

        default:
            break;
    }

    /* Clear Pending */

    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<6);

    /* Enable Interrupts */

    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<6);
}

/*==================================================
    Return Button Event
==================================================*/

BUTTON_EVENT_t Button_GetEvent(BUTTON_t button)
{
    BUTTON_EVENT_t event;

    event = ButtonEvent[button];

    ButtonEvent[button] = BUTTON_EVENT_NONE;

    return event;
}
