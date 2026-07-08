#include "tim.h"



static TIM_Handle timers[] =
{

    [TIMER2] =
    {
        .instance = TIM2,
        .done = 0,
        .active = 0,
        .callback = 0
    },


    [TIMER3] =
    {
        .instance = TIM3,
        .done = 0,
        .active = 0,
        .callback = 0
    },


    [TIMER4] =
    {
        .instance = TIM4,
        .done = 0,
        .active = 0,
        .callback = 0
    }

};




static void Enable_Timer_Clock(Timer_Select timer)
{

    if(timer == TIMER2)
        RCC_APB1ENR |= (1<<0);


    else if(timer == TIMER3)
        RCC_APB1ENR |= (1<<1);


    else
        RCC_APB1ENR |= (1<<2);

}





void TIM_Init(Timer_Select timer)
{

    Enable_Timer_Clock(timer);


    TIM_Handle *t = &timers[timer];


    t->instance->PSC = 7199;


    t->instance->CNT = 0;


    t->instance->CR1 &= ~(1<<0);



    // Update interrupt enable

    t->instance->DIER |= (1<<0);



    // clear flag

    t->instance->SR &= ~(1<<0);



    // NVIC enable

    if(timer == TIMER2)
        NVIC_ISER0 |= (1<<28);


    else if(timer == TIMER3)
        NVIC_ISER0 |= (1<<29);


    else
        NVIC_ISER0 |= (1<<30);

}




void TIM_Start(Timer_Select timer,
               uint32_t ms,
               TIM_Callback cb)
{

    TIM_Handle *t = &timers[timer];


    t->done = 0;

    t->active = 1;

    t->callback = cb;



    /*
        Timer tick:

        72MHz / 7200

        =10kHz

        100us/count

        1ms = 10 counts

    */


    t->instance->ARR = (ms*10)-1;


    t->instance->CNT = 0;


    t->instance->SR &= ~(1<<0);


    t->instance->CR1 |= (1<<0);

}





uint8_t TIM_Done(Timer_Select timer)
{

    return timers[timer].done;

}




void TIM_Clear(Timer_Select timer)
{

    timers[timer].done = 0;

}






static void TIM_Process(Timer_Select timer)
{

    TIM_Handle *t=&timers[timer];


    t->instance->SR &= ~(1<<0);


    t->instance->CR1 &= ~(1<<0);


    t->active=0;


    t->done=1;



    if(t->callback)
    {
        t->callback();
    }

}






void TIM2_IRQHandler(void)
{

    if(TIM2->SR & (1<<0))
    {
        TIM_Process(TIMER2);
    }

}



void TIM3_IRQHandler(void)
{

    if(TIM3->SR & (1<<0))
    {
        TIM_Process(TIMER3);
    }

}



void TIM4_IRQHandler(void)
{

    if(TIM4->SR & (1<<0))
    {
        TIM_Process(TIMER4);
    }

}