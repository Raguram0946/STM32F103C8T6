#ifndef TIM_H_
#define TIM_H_

#include "stm32f103xb.h"
#include <stdint.h>


typedef enum
{
    TIMER2,
    TIMER3,
    TIMER4

}Timer_Select;



void TIM_Init(Timer_Select timer);

uint32_t TIM_GetTick(void);

void TIM_Delay_ms(uint32_t delay);


uint8_t TIM_Expired(uint32_t start, uint32_t delay);



#endif
