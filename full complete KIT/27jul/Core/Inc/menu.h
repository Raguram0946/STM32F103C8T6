#ifndef MENU_H
#define MENU_H

#include <stdint.h>

typedef enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_UART_TERM,
	SCREEN_UART_RECEIVE,
    SCREEN_SPI_TERM,      // placeholder for later
    SCREEN_I2C_TERM,      // placeholder for later
    SCREEN_SD_EXPLORER,   // placeholder for later
    SCREEN_KEYBOARD_INPUT,

    SCREEN_COUNT

} screen_id_t;

/* Call once at startup, after all_init(). Brings up USART1
   at the given baud and draws the main menu. */
void Menu_Init(uint32_t uart_baud);

/* Call once per main loop iteration. Drains any pending
   UART RX bytes into the terminal screen, reads button
   events, updates state, redraws as needed. */
void Menu_Run(void);

#endif
