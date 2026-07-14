#ifndef MENU_H
#define MENU_H

#include <stdint.h>

typedef struct
{
    char *text;
    void (*callback)(void);

}MENU_ITEM;

void Menu_Init(void);

void Menu_Draw(void);

void Menu_Up(void);

void Menu_Down(void);

void Menu_Select(void);

#endif
