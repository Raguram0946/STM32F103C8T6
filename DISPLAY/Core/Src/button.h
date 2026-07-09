/*=============================================================
 * button.h
 * STM32F103 Blue Pill Button Driver
 *
 * Buttons
 * PA0 -> UP
 * PA1 -> DOWN
 * PA2 -> OK
 *
 * Interrupt Driven
 * Debounce using TIM2/TIM3/TIM4
 *============================================================*/

#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>
#include "stm32f1xx.h"

/*-------------------------------------------------------------
 Button IDs
-------------------------------------------------------------*/
typedef enum
{
    BUTTON_UP = 0,
    BUTTON_DOWN,
    BUTTON_OK

}BUTTON_t;

/*-------------------------------------------------------------
 Events
-------------------------------------------------------------*/
typedef enum
{
    BUTTON_EVENT_NONE = 0,
    BUTTON_EVENT_PRESS

}BUTTON_EVENT_t;

/*-------------------------------------------------------------
 API
-------------------------------------------------------------*/
void Button_Init(void);

BUTTON_EVENT_t Button_GetEvent(BUTTON_t button);

/*-------------------------------------------------------------
 Internal Callbacks
 (Used by Timer Driver)
-------------------------------------------------------------*/
void Button_UP_Callback(void);
void Button_DOWN_Callback(void);
void Button_OK_Callback(void);

#endif
