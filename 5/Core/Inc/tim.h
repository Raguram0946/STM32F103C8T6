#ifndef TIM_H
#define TIM_H

#include "stm32f1xx.h"
#include <stdint.h>

/* Debounce time (ms) */
#define TIM_DEBOUNCE_TIME   20

/* Callback */
typedef void (*TIM_Callback)(void);

/* Initialize TIM2 */
void TIM_Init(void);

/* Start one-shot timer */
void TIM_Start(uint32_t ms, TIM_Callback callback);

/* Stop timer */
void TIM_Stop(void);

#endif
