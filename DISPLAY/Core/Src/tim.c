#include "tim.h"


volatile uint32_t millis = 0;



static void TIM_EnableClock(Timer_Select timer)
{

    if(timer == TIMER2)
    {
        RCC->APB1ENR |= (1<<0);
    }


    else if(timer == TIMER3)
    {
        RCC->APB1ENR |= (1<<1);
    }


    else if(timer == TIMER4)
    {
        RCC->APB1ENR |= (1<<2);
    }

}




void TIM_Init(Timer_Select timer)
{


    TIM_EnableClock(timer);



    TIM_TypeDef *TIMx;


    if(timer == TIMER2)
    {
        TIMx = TIM2;

        NVIC_EnableIRQ(TIM2_IRQn);
    }


    else if(timer == TIMER3)
    {
        TIMx = TIM3;

        NVIC_EnableIRQ(TIM3_IRQn);
    }


    else
    {
        TIMx = TIM4;

        NVIC_EnableIRQ(TIM4_IRQn);
    }



    /*
        72MHz timer clock

        PSC  = 7199

        72MHz / 7200 = 10kHz

        ARR = 9

        10kHz /10 = 1kHz

        interrupt every 1ms

    */


    TIMx->PSC = 7199;

    TIMx->ARR = 9;



    TIMx->CNT = 0;



    // Update interrupt enable

    TIMx->DIER |= (1<<0);



    // Enable timer

    TIMx->CR1 |= (1<<0);



}



uint32_t TIM_GetTick(void)
{

    return millis;

}



void TIM_Delay_ms(uint32_t delay)
{

    uint32_t start = millis;


    while((millis-start)<delay)
    {

    }

}



uint8_t TIM_Expired(uint32_t start,uint32_t delay)
{

    if((millis-start)>=delay)
        return 1;


    return 0;

}






void TIM2_IRQHandler(void)
{

    if(TIM2->SR & (1<<0))
    {

        TIM2->SR &= ~(1<<0);


        millis++;

    }

}





void TIM3_IRQHandler(void)
{

    if(TIM3->SR & (1<<0))
    {

        TIM3->SR &= ~(1<<0);


        millis++;

    }

}





void TIM4_IRQHandler(void)
{

    if(TIM4->SR & (1<<0))
    {

        TIM4->SR &= ~(1<<0);


        millis++;

    }

}
