/*
 * terminal.c
 *
 *  Created on: Aug 18, 2026
 *      Author: PCB 18
 */


/*
 * terminal.c
 *
 *  Created on: Jul 15, 2026
 *      Author: PCB 18
 */
#include<terminal.h>
#include<stdint.h>

static char terminal_buffer[terminal_row][terminal_col+1];
static uint8_t cursor_x =0;
static uint8_t cursor_y =0;


void terminal_init(void)
{
    for(uint8_t row = 0; row < terminal_row; row++)
    {
        for(uint8_t col = 0; col < terminal_col; col++)
        {
            terminal_buffer[row][col] = ' ';
        }

        terminal_buffer[row][terminal_col] = '\0';
    }

    cursor_x = 0;
    cursor_y = 0;

    /* Debug message */
    terminal_putchar('T');
    terminal_putchar('E');
    terminal_putchar('R');
    terminal_putchar('M');
    terminal_putchar('I');
    terminal_putchar('N');
    terminal_putchar('A');
    terminal_putchar('L');
    terminal_putchar(' ');
    terminal_putchar('O');
    terminal_putchar('N');
}

void terminal_putchar(char c)
{
    /* Handle newline first */
    if(c == '\n')
    {
        cursor_x = 0;
        cursor_y++;

        if(cursor_y >= terminal_row)
        {
            terminal_scroll();
        }

        return;
    }

    /* Store character */
    terminal_buffer[cursor_y][cursor_x] = c;

    cursor_x++;

    /* Next line if end of row */
    if(cursor_x >= terminal_col)
    {
        cursor_x = 0;
        cursor_y++;

        if(cursor_y >= terminal_row)
        {
            terminal_scroll();
        }
    }
}
void terminal_scroll(){

	    for(uint8_t row = 1; row < terminal_row; row++)
	    {
	        for(uint8_t col = 0; col <= terminal_col; col++)
	        {
	            terminal_buffer[row - 1][col] =
	            terminal_buffer[row][col];
	        }
	    }

	    for(uint8_t col = 0; col < terminal_col; col++)
	    {
	        terminal_buffer[terminal_row - 1][col] = ' ';
	    }

	    terminal_buffer[terminal_row - 1][terminal_col] = '\0';

	    cursor_y = terminal_row - 1;
	    cursor_x = 0;

}

void terminal_render(void)
{
    OLED_CLEAR();

    for(uint8_t row = 0; row < terminal_row; row++)
    {
        OLED_DRAWSTR(0, row * 8, terminal_buffer[row], 1);
    }
}
void terminal_task(void)
{
    while(UART_Available())
    {
        char c = UART_Read();

        terminal_putchar(c);
    }
}
