#ifndef TIM_H
#define TIM_H

#include "stm32f103_regs.h"


typedef enum
{
    TIMER2,
    TIMER3,
    TIMER4

}Timer_Select;



void TIM_Init(Timer_Select timer);

void TIM_Start(Timer_Select timer, uint32_t ms);

uint8_t TIM_Done(Timer_Select timer);



#endif
