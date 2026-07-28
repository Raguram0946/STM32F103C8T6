/*
 * button.c
 *
 *  Created on: Jul 27, 2026
 *      Author: PCB 18
 */


#include "button.h"
#include "tim.h"
#include"stm32f1xx.h"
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
	/* Enable GPIOA, GPIOB and AFIO */
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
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
			/* PB4, PB5 Input Pull-up */

			GPIOB->CRL &= ~(
			        (0xF << 16) |
			        (0xF << 20));

			GPIOB->CRL |=
			        (0x8 << 16) |
			        (0x8 << 20);

			GPIOB->ODR |=
			        (1<<4) |
			        (1<<5);
    /* EXTI Source = Port A */
    /* EXTI0 -> PA0 */
    AFIO->EXTICR[0] &= ~AFIO_EXTICR1_EXTI0;

    /* EXTI1 -> PA1 */
    AFIO->EXTICR[0] &= ~AFIO_EXTICR1_EXTI1;

    /* EXTI4 -> PB4 */
    AFIO->EXTICR[1] &= ~(0xF << 0);
    AFIO->EXTICR[1] |=  (0x1 << 0);

    /* EXTI5 -> PB5 */
    AFIO->EXTICR[1] &= ~(0xF << 4);
    AFIO->EXTICR[1] |=  (0x1 << 4);
    /* EXTI6 -> PA6 */
    AFIO->EXTICR[1] &= ~AFIO_EXTICR2_EXTI6;

    EXTI->FTSR |=
            (1<<0) |
            (1<<1) |
            (1<<4) |
            (1<<5) |
            (1<<6);

    EXTI->RTSR &= ~(
            (1<<0) |
            (1<<1) |
            (1<<4) |
            (1<<5) |
            (1<<6));
    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<4) |
            (1<<5) |
            (1<<6);

    /* Enable Interrupt */
    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<4) |
            (1<<5) |
            (1<<6);
    /* NVIC */
    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}

/*==================================================
    Start Debounce
==================================================*/

static void Button_StartDebounce(BUTTON_t button)
{
    PendingButton = button;

    EXTI->IMR &=~(
               (1<<0) |
               (1<<1) |
               (1<<2) |
               (1<<3) |
               (1<<6));

    TIM_Start(1000, Button_Debounce);
}

/*==================================================
    EXTI Interrupts
==================================================*/
void EXTI4_IRQHandler(void)
{
    if(EXTI->PR & (1<<4))
    {
        EXTI->PR = (1<<4);
        Button_StartDebounce(BUTTON_LEFT);
    }
}

void EXTI9_5_IRQHandler(void)
{
    if(EXTI->PR & (1<<5))
    {
        EXTI->PR = (1<<5);
        Button_StartDebounce(BUTTON_RIGHT);
    }

    if(EXTI->PR & (1<<6))
    {
        EXTI->PR = (1<<6);
        Button_StartDebounce(BUTTON_UP);
    }
}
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

            if((GPIOA->IDR & (1<<0)) == 0)
            {
                ButtonEvent[BUTTON_OK] = BUTTON_EVENT_PRESS;
            }
            break;

        case BUTTON_LEFT:

            if((GPIOB->IDR & (1<<4)) == 0)
            {
                ButtonEvent[BUTTON_LEFT] = BUTTON_EVENT_PRESS;
            }
            break;

        case BUTTON_RIGHT:

            if((GPIOB->IDR & (1<<5)) == 0)
            {
                ButtonEvent[BUTTON_RIGHT] = BUTTON_EVENT_PRESS;
            }
            break;

        default:
            break;
    }

    /* Clear all pending EXTI flags */

    EXTI->PR =
            (1<<0) |
            (1<<1) |
            (1<<4) |
            (1<<5) |
            (1<<6);

    /* Re-enable interrupts */

    EXTI->IMR |=
            (1<<0) |
            (1<<1) |
            (1<<4) |
            (1<<5) |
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
