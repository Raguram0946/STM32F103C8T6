#include "tim.h"



volatile uint8_t tim2_done = 0;
volatile uint8_t tim3_done = 0;
volatile uint8_t tim4_done = 0;



static TIM_TypeDef* GetTimer(Timer_Select timer)
{

    if(timer == TIMER2)
        return TIM2;

    else if(timer == TIMER3)
        return TIM3;

    else
        return TIM4;

}



void TIM_Start(Timer_Select timer,uint32_t ms)
{

    TIM_TypeDef *TIMx = GetTimer(timer);


    /*
        1ms timer tick

        PSC = 7199
        ARR = ms-1

    */


    TIMx->CNT = 0;

    TIMx->ARR = ms-1;


    TIMx->SR &= ~(1<<0);


    TIMx->DIER |= (1<<0);


    TIMx->CR1 |= (1<<0);

}



uint8_t TIM_Done(Timer_Select timer)
{

    if(timer == TIMER2)
        return tim2_done;


    if(timer == TIMER3)
        return tim3_done;


    return tim4_done;

}



void TIM2_IRQHandler(void)
{

    if(TIM2->SR & (1<<0))
    {

        TIM2->SR &= ~(1<<0);

        TIM2->CR1 &= ~(1<<0);


        tim2_done = 1;

    }

}



void TIM3_IRQHandler(void)
{

    if(TIM3->SR & (1<<0))
    {

        TIM3->SR &= ~(1<<0);

        TIM3->CR1 &= ~(1<<0);


        tim3_done = 1;

    }

}



void TIM4_IRQHandler(void)
{

    if(TIM4->SR & (1<<0))
    {

        TIM4->SR &= ~(1<<0);

        TIM4->CR1 &= ~(1<<0);


        tim4_done = 1;

    }

}
