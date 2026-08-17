/*
 * tim.c
 *
 *  Created on: Jul 27, 2026
 *      Author: PCB 18
 */


/*
 * tim.c
 *
 *  Created on: Jul 14, 2026
 *      Author: PCB 18
 */


#include "tim.h"

/*--------------------------------------------------
    Private
--------------------------------------------------*/

static TIM_Callback TimerCallback = 0;

/*--------------------------------------------------
    TIM2 Init
--------------------------------------------------*/

void TIM_Init(void)
{
    /* Enable TIM2 clock */
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    /* Stop timer */
    TIM2->CR1 = 0;

    /* 72MHz / 7200 = 10kHz
       1 count = 100us
    */
    TIM2->PSC = 7999;

    /* Load prescaler */
    TIM2->EGR = TIM_EGR_UG;

    /* Update interrupt */
    TIM2->DIER |= TIM_DIER_UIE;

    /* Clear pending flag */
    TIM2->SR = 0;

    /* Enable NVIC */
    NVIC_EnableIRQ(TIM2_IRQn);
}

/*--------------------------------------------------
    Start One-Shot Timer
--------------------------------------------------*/

void TIM_Start(uint32_t ms, TIM_Callback callback)
{
    TimerCallback = callback;

    /* Stop timer */
    TIM2->CR1 &= ~TIM_CR1_CEN;

    /* Reset counter */
    TIM2->CNT = 0;

    /* 1ms = 10 counts */
    TIM2->ARR = (ms * 10) - 1;

    /* Load ARR */
    TIM2->EGR = TIM_EGR_UG;

    /* Clear interrupt flag */
    TIM2->SR = 0;

    /* Start */
    TIM2->CR1 |= TIM_CR1_CEN;
}

/*--------------------------------------------------
    Stop Timer
--------------------------------------------------*/

void TIM_Stop(void)
{
    TIM2->CR1 &= ~TIM_CR1_CEN;
}

/*--------------------------------------------------
    TIM2 Interrupt
--------------------------------------------------*/

void TIM2_IRQHandler(void)
{
    if(TIM2->SR & TIM_SR_UIF)
    {
        /* Clear flag */
        TIM2->SR &= ~TIM_SR_UIF;

        /* One-shot */
        TIM_Stop();

        if(TimerCallback)
        {
            TimerCallback();
        }
    }
}
