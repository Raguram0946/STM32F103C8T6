#ifndef BUTTON_H
#define BUTTON_H

#include "stm32f1xx.h"
#include <stdint.h>

/*=============================
    Buttons
=============================*/
typedef enum
{
    BUTTON_OK = 0,
    BUTTON_DOWN,
    BUTTON_UP,
    BUTTON_LEFT,
    BUTTON_RIGHT,

    BUTTON_COUNT

} BUTTON_t;

/*=============================
    Events
=============================*/
typedef enum
{
    BUTTON_EVENT_NONE = 0,
    BUTTON_EVENT_PRESS

}BUTTON_EVENT_t;

/*=============================
    API
=============================*/
void Button_Init(void);

BUTTON_EVENT_t Button_GetEvent(BUTTON_t button);

#endif
