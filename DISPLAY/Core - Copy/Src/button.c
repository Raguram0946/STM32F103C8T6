
/*=============================================================
 * button.c
 * STM32F103 Blue Pill Button Driver
 *
 * PA0 -> UP
 * PA1 -> DOWN
 * PA2 -> OK
 *
 * Active LOW
 * Uses:
 *      TIM2 -> UP debounce
 *      TIM3 -> DOWN debounce
 *      TIM4 -> OK debounce
 *
 * Requires:
 *      TIM_Start(timer, time_ms, callback);
 *
 * No HAL
 * No LL
 * Register Level
 *============================================================*/

#include "button.h"
#include "tim.h"

/*-------------------------------------------------------------
Debounce Time
-------------------------------------------------------------*/
#define BUTTON_DEBOUNCE_TIME      20

/*-------------------------------------------------------------
Events
-------------------------------------------------------------*/
static volatile BUTTON_EVENT_t ButtonEvent[3] =
{
    BUTTON_EVENT_NONE,
    BUTTON_EVENT_NONE,
    BUTTON_EVENT_NONE
};

/*-------------------------------------------------------------
Button Init
-------------------------------------------------------------*/
void Button_Init(void)
{
    /* Enable GPIOA + AFIO */
    RCC->APB2ENR |= (1<<2);      // GPIOA
    RCC->APB2ENR |= (1<<0);      // AFIO

    /*---------------------------------------------------------
      PA0 PA1 PA2 Input Pull-Up/Pull-Down
    ---------------------------------------------------------*/

    GPIOA->CRL &= ~(0xFFF);

    /*
        MODE = 00
        CNF  = 10
    */

    GPIOA->CRL |=
            (0x8 << 0) |
            (0x8 << 4) |
            (0x8 << 8);

    /* Pull-Up */
    GPIOA->ODR |=
            (1<<0) |
            (1<<1) |
            (1<<2);

    /*---------------------------------------------------------
      EXTI Source = Port A
    ---------------------------------------------------------*/

    AFIO->EXTICR[0] &= ~(
            AFIO_EXTICR1_EXTI0 |
            AFIO_EXTICR1_EXTI1 |
            AFIO_EXTICR1_EXTI2);

    /*---------------------------------------------------------
      Falling Edge Trigger
    ---------------------------------------------------------*/

    EXTI->FTSR |=
            (1<<0) |
            (1<<1) |
            (1<<2);

    EXTI->RTSR &= ~(
            (1<<0) |
            (1<<1) |
            (1<<2));

    /* Clear Pending */
    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<2);

    /* Enable Interrupts */
    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<2);

    /* NVIC */
    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI2_IRQn);
}

/*-------------------------------------------------------------
Return Event
-------------------------------------------------------------*/
BUTTON_EVENT_t Button_GetEvent(BUTTON_t button)
{
    BUTTON_EVENT_t event;

    event = ButtonEvent[button];

    ButtonEvent[button] = BUTTON_EVENT_NONE;

    return event;
}

/*=============================================================
EXTI IRQs
=============================================================*/

void EXTI0_IRQHandler(void)
{
    if(EXTI->PR & (1<<0))
    {
        EXTI->PR = (1<<0);

        EXTI->IMR &= ~(1<<0);

        TIM_Start(TIMER2,
                  BUTTON_DEBOUNCE_TIME,
                  Button_UP_Callback);
    }
}

void EXTI1_IRQHandler(void)
{
    if(EXTI->PR & (1<<1))
    {
        EXTI->PR = (1<<1);

        EXTI->IMR &= ~(1<<1);

        TIM_Start(TIMER3,
                  BUTTON_DEBOUNCE_TIME,
                  Button_DOWN_Callback);
    }
}

void EXTI2_IRQHandler(void)
{
    if(EXTI->PR & (1<<2))
    {
        EXTI->PR = (1<<2);

        EXTI->IMR &= ~(1<<2);

        TIM_Start(TIMER4,
                  BUTTON_DEBOUNCE_TIME,
                  Button_OK_Callback);
    }
}

/*=============================================================
Timer Callbacks
=============================================================*/

void Button_UP_Callback(void)
{
    if((GPIOA->IDR & (1<<0)) == 0)
    {
        ButtonEvent[BUTTON_UP] = BUTTON_EVENT_PRESS;
    }

    EXTI->PR = (1<<0);

    EXTI->IMR |= (1<<0);
}

void Button_DOWN_Callback(void)
{
    if((GPIOA->IDR & (1<<1)) == 0)
    {
        ButtonEvent[BUTTON_DOWN] = BUTTON_EVENT_PRESS;
    }

    EXTI->PR = (1<<1);

    EXTI->IMR |= (1<<1);
}

void Button_OK_Callback(void)
{
    if((GPIOA->IDR & (1<<2)) == 0)
    {
        ButtonEvent[BUTTON_OK] = BUTTON_EVENT_PRESS;
    }

    EXTI->PR = (1<<2);

    EXTI->IMR |= (1<<2);
}
