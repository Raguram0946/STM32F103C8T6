/*
 * terminal.h
 *
 *  Created on: Jul 15, 2026
 *      Author: PCB 18
 */

#ifndef INC_TERMINAL_H_
#define INC_TERMINAL_H_

#define terminal_row 8
#define terminal_col 21
void  terminal_init(void);
void terminal_putchar(char c);
void terminal_task(void);
void terminal_render(void);

#endif /* INC_TERMINAL_H_ */
