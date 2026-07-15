/*
 * terminal.c
 *
 *  Created on: Jul 15, 2026
 *      Author: PCB 18
 */
#include<terminal.h>


static char terminal_buffer[terminal_row][terminal_col+1];
static uint8_t cursor_x =0;
static uint8_t cursor_y =0;


void terminal_init(){
	for(uint8_t row = 0 ;row<terminal_row;row++){
		for(uint8_t col=0;col<terminal_col;col++){
			terminal_buffer[row][col]=' ';
		}
		terminal_buffer[row][terminal_col]='\0';
	}
	cursor_x =0;
	cursor_y =0;
}
void terminal_putchar(char c){

	terminal_buffer[cursor_x][cursor_y]=c;
	cursor_x++;
	if(cursor>=terminal_col){
		cursor_x=0;
		cursor_y++;
	}
	if(c=='\n'){
		cursor_x=0;
		cursor_y++;
		return;
	}
}
void terminal_scroll(){

	    for(uint8_t row = 1; row < TERM_ROWS; row++)
	    {
	        for(uint8_t col = 0; col <= TERM_COLS; col++)
	        {
	            terminal_buffer[row - 1][col] =
	            terminal_buffer[row][col];
	        }
	    }

	    for(uint8_t col = 0; col < TERM_COLS; col++)
	    {
	        terminal_buffer[TERM_ROWS - 1][col] = ' ';
	    }

	    terminal_buffer[TERM_ROWS - 1][TERM_COLS] = '\0';

	    cursor_y = TERM_ROWS - 1;
	    cursor_x = 0;

}
void terminal_render(){
	OLED_BufferClear();
	for(uint8_t row =0;row<terminal_row;row++){
		OLED_DrawString(0,row*8,terminal_buffer[row]);
	}

}
void Terminal_Task(void)
{
    while(UART_Available())
    {
        char c = UART_Read();

        Terminal_PutChar(c);
    }
}
