#ifndef UI_H
#define UI_H

#include <stdint.h>

typedef enum
{
    SCREEN_MENU,
    SCREEN_BAUD,
    SCREEN_TERMINAL,
    SCREEN_ABOUT

}UI_Screen;

extern UI_Screen currentScreen;

void UI_Init(void);
void UI_Update(void);

void UI_ButtonUp(void);
void UI_ButtonDown(void);
void UI_ButtonOK(void);
void UI_ButtonBack(void);

#endif
