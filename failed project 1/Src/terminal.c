#include "terminal.h"
#include "ssd1306.h"
#include <string.h>

static char screen[TERM_ROWS][TERM_COLS + 1];

static uint8_t cursorX = 0;
static uint8_t cursorY = 0;
void Terminal_Init(void)
{
    memset(screen,' ',sizeof(screen));

    for(int i=0;i<TERM_ROWS;i++)
        screen[i][TERM_COLS]='\0';

    cursorX=0;
    cursorY=0;
}
static void ScrollUp(void)
{
    for(int i=0;i<TERM_ROWS-1;i++)
    {
        memcpy(screen[i],screen[i+1],TERM_COLS+1);
    }

    memset(screen[TERM_ROWS-1],' ',TERM_COLS);

    screen[TERM_ROWS-1][TERM_COLS]='\0';
}
static void NewLine(void)
{
    cursorX=0;

    cursorY++;

    if(cursorY>=TERM_ROWS)
    {
        ScrollUp();

        cursorY=TERM_ROWS-1;
    }
}
void Terminal_AddChar(char c)
{
    if(c=='\r')
        return;

    if(c=='\n')
    {
        NewLine();
        return;
    }

    screen[cursorY][cursorX]=c;

    cursorX++;

    if(cursorX>=TERM_COLS)
    {
        NewLine();
    }
}
void Terminal_Draw(void)
{
    SSD1306_Clear();

    SSD1306_SetCursor(0,0);
    SSD1306_WriteString("Terminal");

    SSD1306_DrawLine(0,10,127,10);

    for(int i=0;i<TERM_ROWS;i++)
    {
        SSD1306_SetCursor(0,14+i*8);

        SSD1306_WriteString(screen[i]);
    }

    SSD1306_UpdateScreen();
}
void Terminal_Clear(void)
{
    Terminal_Init();
}
