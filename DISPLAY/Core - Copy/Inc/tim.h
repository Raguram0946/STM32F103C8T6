#ifndef TIM_H
#define TIM_H

#include "stm32f103_regs.h"
#include <stdint.h>


typedef enum
{
    TIMER2,
    TIMER3,
    TIMER4

}Timer_Select;



typedef void (*TIM_Callback)(void);



typedef struct
{

    TIM_TypeDef *instance;

    uint8_t done;

    uint8_t active;

    TIM_Callback callback;


}TIM_Handle;



void TIM_Init(Timer_Select timer);


void TIM_Start(Timer_Select timer,
               uint32_t ms,
               TIM_Callback cb);



uint8_t TIM_Done(Timer_Select timer);



void TIM_Clear(Timer_Select timer);



#endif