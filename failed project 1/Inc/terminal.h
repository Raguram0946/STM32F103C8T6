#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>

#define TERM_ROWS   6
#define TERM_COLS   21

void Terminal_Init(void);
void Terminal_AddChar(char c);
void Terminal_Draw(void);
void Terminal_Clear(void);

#endif
