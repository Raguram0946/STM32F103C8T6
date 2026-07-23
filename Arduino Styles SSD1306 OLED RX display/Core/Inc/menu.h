#ifndef MENU_H
#define MENU_H

#include <stdint.h>

#define MENU_ITEMS    5

void Menu_Init(void);

void Menu_Draw(void);

void Menu_Up(void);

void Menu_Down(void);

uint32_t Menu_GetBaud(void);

#endif
