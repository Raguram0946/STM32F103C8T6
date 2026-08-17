#include "menu.h"
#include "button.h"
#include "usart.h"
#include "ringbuf.h"
#include "terminal.h"
#include <string.h>

/*============================================================
    Hardware reality check: only 3 buttons exist
    (BUTTON_UP, BUTTON_DOWN, BUTTON_OK - see button.h).
    There is no dedicated SELECT/BACK button, so *every*
    screen in this file is built as a small navigable list
    (UP/DOWN move a cursor, OK activates whatever the cursor
    is on) - including "go back to main menu", which is just
    another list item, not a separate button.
============================================================*/

/*----------------------------------------------------------
    External hooks from your existing OLED/keyboard module
    NOTE: original driver naming only - no ssd1306.h calls
    anywhere in this file.
----------------------------------------------------------*/
extern void keyboardscreen(void);
extern void keyboard_init(void);
extern void keyboard_select(void);
extern void keyboard_nextkey(void);
extern void keyboard_prevkey(void);
extern char  textbuffer[];
extern volatile uint8_t keyboard_finished;

extern void OLED_CLEAR(void);
extern void OLED_UPDATE(void);
extern void OLED_DRAWSTR(uint8_t x, uint8_t y, char *str, uint8_t color);
extern void OLED_FILLRECT(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint8_t color);

/*----------------------------------------------------------
    Button helpers (consuming edge-triggered events)
----------------------------------------------------------*/
static uint8_t btn_up(void)   { return Button_GetEvent(BUTTON_UP)   == BUTTON_EVENT_PRESS; }
static uint8_t btn_down(void) { return Button_GetEvent(BUTTON_DOWN) == BUTTON_EVENT_PRESS; }
static uint8_t btn_ok(void)   { return Button_GetEvent(BUTTON_OK)   == BUTTON_EVENT_PRESS; }

/*----------------------------------------------------------
    Screen state
----------------------------------------------------------*/
static screen_id_t current_screen = SCREEN_MAIN_MENU;

static void Menu_ChangeScreen(screen_id_t next);

/*----------------------------------------------------------
    Forward declarations - needed because these are
    referenced inside item arrays before their definitions
    appear further down the file.
----------------------------------------------------------*/
static void Goto_UartTerm(void);
static void Goto_SpiTerm(void);
static void Goto_I2cTerm(void);
static void Goto_SdExplorer(void);
static void Goto_KeyboardFreeType(void);
static void Goto_KeyboardForUartSend(void);
static void Goto_UardReceive(void);
static void MainMenu_Enter(void);

/*----------------------------------------------------------
    Generic list-menu: an array of {label, on_select}.
    Used for the main menu, the UART screen, and every
    placeholder screen. Selecting an item just calls
    item->on_select() - no switch needed anywhere.
----------------------------------------------------------*/
typedef struct
{
    const char *label;
    void (*on_select)(void);

} list_item_t;

typedef struct
{
    const char        *title;
    const list_item_t *items;
    uint8_t             count;
    uint8_t             cursor;
    uint8_t             top_y;      /* y pixel where the list starts */

} list_menu_t;

static void ListMenu_Draw(list_menu_t *m)
{
    OLED_FILLRECT(0, 0, 127, 9, 1);
    OLED_DRAWSTR(2, 1, (char *)m->title, 0);

    for(uint8_t i = 0; i < m->count; i++)
    {
        uint8_t y = m->top_y + (i * 10);

        if(i == m->cursor)
        {
            OLED_FILLRECT(0, y, 127, y + 9, 1);
            OLED_DRAWSTR(4, y + 1, (char *)m->items[i].label, 0);
        }
        else
        {
            OLED_DRAWSTR(4, y + 1, (char *)m->items[i].label, 1);
        }
    }
}

static void ListMenu_HandleInput(list_menu_t *m, void (*redraw)(void))
{
    if(btn_up())
    {
        m->cursor = (m->cursor == 0) ? (m->count - 1) : (m->cursor - 1);
        redraw();
    }
    else if(btn_down())
    {
        m->cursor = (m->cursor == m->count - 1) ? 0 : (m->cursor + 1);
        redraw();
    }
    else if(btn_ok())
    {
        m->items[m->cursor].on_select();
    }
}

/*----------------------------------------------------------
    MAIN MENU
----------------------------------------------------------*/
static const list_item_t main_menu_items[] =
{
    { "UART Terminal", Goto_UartTerm         },
    { "SPI Bus",       Goto_SpiTerm          },
    { "I2C Bus",       Goto_I2cTerm          },
    { "SD Card",       Goto_SdExplorer       },
    { "Text Input",    Goto_KeyboardFreeType }
};

static list_menu_t main_menu =
{
    .title  = "MAIN MENU",
    .items  = main_menu_items,
    .count  = sizeof(main_menu_items) / sizeof(main_menu_items[0]),
    .cursor = 0,
    .top_y  = 12
};

static void MainMenu_Draw(void)
{
    OLED_CLEAR();
    ListMenu_Draw(&main_menu);
    OLED_UPDATE();
}

static void MainMenu_Enter(void)
{
    main_menu.cursor = 0;
    current_screen = SCREEN_MAIN_MENU;
    MainMenu_Draw();
}

static void MainMenu_HandleInput(void)
{
    ListMenu_HandleInput(&main_menu, MainMenu_Draw);
}

/*----------------------------------------------------------
    UART TERMINAL (send screen)

    Top area = scrollback of received bytes.
    Bottom rows = a mini list-menu: Send Message /
    Receive Message / Back.
----------------------------------------------------------*/
#define UART_TERM_COLS 21
#define UART_TERM_ROWS 3

static char    uart_term_buf[UART_TERM_ROWS][UART_TERM_COLS + 1];
static uint8_t uart_term_col = 0;
static uint8_t uart_term_row = 0;

static const list_item_t uart_menu_items[] =
{
    { "Send Message",    Goto_KeyboardForUartSend },
    { "Receive Message", Goto_UardReceive         },
    { "Back",            MainMenu_Enter           }
};

static list_menu_t uart_menu =
{
    .title  = "UART",
    .items  = uart_menu_items,
    .count  = sizeof(uart_menu_items) / sizeof(uart_menu_items[0]),
    .cursor = 0,
    .top_y  = 34   /* scrollback occupies rows 10-33 (3 lines x 8px); list starts right after */
};

static void UartTerm_Draw(void)
{
    OLED_CLEAR();

    for(uint8_t r = 0; r < UART_TERM_ROWS; r++)
    {
        OLED_DRAWSTR(0, 10 + (r * 8), uart_term_buf[r], 1);
    }

    ListMenu_Draw(&uart_menu);
    OLED_UPDATE();
}

static void UartTerm_AppendChar(char c)
{
    if(c == '\n' || c == '\r')
    {
        uart_term_col = 0;
        uart_term_row++;
    }
    else
    {
        if(uart_term_col >= UART_TERM_COLS)
        {
            uart_term_col = 0;
            uart_term_row++;
        }

        uart_term_buf[uart_term_row][uart_term_col]     = c;
        uart_term_buf[uart_term_row][uart_term_col + 1] = '\0';
        uart_term_col++;
    }

    if(uart_term_row >= UART_TERM_ROWS)
    {
        for(uint8_t r = 0; r < UART_TERM_ROWS - 1; r++)
        {
            memcpy(uart_term_buf[r], uart_term_buf[r + 1], UART_TERM_COLS + 1);
        }

        memset(uart_term_buf[UART_TERM_ROWS - 1], 0, UART_TERM_COLS + 1);

        uart_term_row = UART_TERM_ROWS - 1;
        uart_term_col = 0;
    }
}

/* Drains the RX ring buffer. Called every Menu_Run() tick
   regardless of which screen is active, so nothing is lost
   while you're sitting in the main menu, for example. */
static void UartTerm_PollRx(void)
{
    uint8_t got_data = 0;

    /* SCREEN_UART_RECEIVE owns the ring buffer itself via
       terminal_task() - don't also drain it here, or the two
       consumers race for the same bytes and each one looks
       like it's randomly missing data. */
    if(current_screen == SCREEN_UART_RECEIVE)
    {
        return;
    }

    while(UART_Available())
    {
        UartTerm_AppendChar((char)UART_Read());
        got_data = 1;
    }

    if(got_data && current_screen == SCREEN_UART_TERM)
    {
        UartTerm_Draw();
    }
}

static void UartTerm_Enter(void)
{
    uart_menu.cursor = 0;
    UartTerm_Draw();
}

static void UartTerm_HandleInput(void)
{
    ListMenu_HandleInput(&uart_menu, UartTerm_Draw);
}

/*----------------------------------------------------------
    UART RECEIVE (full-screen live view, using your
    terminal.c/terminal_init/terminal_task/terminal_render).
    No sub-menu here - nothing to select but "go back", so
    OK alone returns to the main menu.
----------------------------------------------------------*/
static void UartReceive_Enter(void)
{
    terminal_init();     /* clears buffer, prints "TERMINAL ON" */
    terminal_render();   /* draws into the OLED buffer */
    OLED_UPDATE();
}

static void UartReceive_HandleInput(void)
{
    terminal_task();     /* drains UART_Available()/UART_Read() */
    terminal_render();
    OLED_UPDATE();

    if(btn_ok())
    {
        MainMenu_Enter();
    }
}

static void Goto_UardReceive(void)
{
    Menu_ChangeScreen(SCREEN_UART_RECEIVE);
}

/*----------------------------------------------------------
    PLACEHOLDER SCREENS (SPI / I2C / SD)
    Single-item "Back" list each - swap these out for real
    screens later without touching Menu_Run's dispatch table.
----------------------------------------------------------*/
static const list_item_t back_only_item[] =
{
    { "Back", MainMenu_Enter }
};

static list_menu_t spi_menu = { "SPI BUS (coming soon)", back_only_item, 1, 0, 30 };
static list_menu_t i2c_menu = { "I2C BUS (coming soon)", back_only_item, 1, 0, 30 };
static list_menu_t sd_menu  = { "SD CARD (coming soon)", back_only_item, 1, 0, 30 };

static void SpiTerm_Draw(void)    { OLED_CLEAR(); ListMenu_Draw(&spi_menu); OLED_UPDATE(); }
static void I2cTerm_Draw(void)    { OLED_CLEAR(); ListMenu_Draw(&i2c_menu); OLED_UPDATE(); }
static void SdExplorer_Draw(void) { OLED_CLEAR(); ListMenu_Draw(&sd_menu);  OLED_UPDATE(); }

static void SpiTerm_Enter(void)    { spi_menu.cursor = 0; SpiTerm_Draw(); }
static void I2cTerm_Enter(void)    { i2c_menu.cursor = 0; I2cTerm_Draw(); }
static void SdExplorer_Enter(void) { sd_menu.cursor  = 0; SdExplorer_Draw(); }

static void SpiTerm_HandleInput(void)    { ListMenu_HandleInput(&spi_menu, SpiTerm_Draw); }
static void I2cTerm_HandleInput(void)    { ListMenu_HandleInput(&i2c_menu, I2cTerm_Draw); }
static void SdExplorer_HandleInput(void) { ListMenu_HandleInput(&sd_menu,  SdExplorer_Draw); }

/*----------------------------------------------------------
    KEYBOARD / TEXT INPUT SCREEN

    Shared by two entry points:
      - "Text Input" from the main menu (just types, no TX)
      - "Send Message" from the UART screen (TX on finish)
----------------------------------------------------------*/
static uint8_t     keyboard_tx_on_finish  = 0;
static screen_id_t keyboard_return_screen = SCREEN_MAIN_MENU;

static void KeyboardScreen_Enter(void)
{
    keyboard_init();
    keyboardscreen();
}

static void KeyboardScreen_HandleInput(void)
{
    if(btn_up())   { keyboard_prevkey(); }
    if(btn_down()) { keyboard_nextkey(); }
    if(btn_ok())   { keyboard_select();  }

    if(keyboard_finished)
    {
        keyboard_finished = 0;

        if(keyboard_tx_on_finish && textbuffer[0] != '\0')
        {
            USART1_SendString(textbuffer);
            USART1_SendString("\r\n");
        }

        Menu_ChangeScreen(keyboard_return_screen);
    }
}

static void Goto_KeyboardFreeType(void)
{
    keyboard_tx_on_finish  = 0;
    keyboard_return_screen = SCREEN_MAIN_MENU;
    Menu_ChangeScreen(SCREEN_KEYBOARD_INPUT);
}

static void Goto_KeyboardForUartSend(void)
{
    keyboard_tx_on_finish  = 1;
    keyboard_return_screen = SCREEN_UART_TERM;
    Menu_ChangeScreen(SCREEN_KEYBOARD_INPUT);
}

/*----------------------------------------------------------
    Screen dispatch table - struct of function pointers,
    indexed by screen_id_t. Menu_Run() never branches on
    which screen is active except through this table.
----------------------------------------------------------*/
typedef struct
{
    void (*enter)(void);
    void (*handle_input)(void);

} screen_ops_t;

static const screen_ops_t screens[SCREEN_COUNT] =
{
    [SCREEN_MAIN_MENU]      = { MainMenu_Enter,       MainMenu_HandleInput       },
    [SCREEN_UART_TERM]      = { UartTerm_Enter,        UartTerm_HandleInput       },
    [SCREEN_UART_RECEIVE]   = { UartReceive_Enter,     UartReceive_HandleInput    },
    [SCREEN_SPI_TERM]       = { SpiTerm_Enter,         SpiTerm_HandleInput        },
    [SCREEN_I2C_TERM]       = { I2cTerm_Enter,         I2cTerm_HandleInput        },
    [SCREEN_SD_EXPLORER]    = { SdExplorer_Enter,      SdExplorer_HandleInput     },
    [SCREEN_KEYBOARD_INPUT] = { KeyboardScreen_Enter,  KeyboardScreen_HandleInput }
};

static void Menu_ChangeScreen(screen_id_t next)
{
    current_screen = next;
    screens[next].enter();
}

static void Goto_UartTerm(void)   { Menu_ChangeScreen(SCREEN_UART_TERM); }
static void Goto_SpiTerm(void)    { Menu_ChangeScreen(SCREEN_SPI_TERM); }
static void Goto_I2cTerm(void)    { Menu_ChangeScreen(SCREEN_I2C_TERM); }
static void Goto_SdExplorer(void) { Menu_ChangeScreen(SCREEN_SD_EXPLORER); }

/*----------------------------------------------------------
    Public API
----------------------------------------------------------*/
void Menu_Init(uint32_t uart_baud)
{
    USART1_Init(uart_baud);

    memset(uart_term_buf, 0, sizeof(uart_term_buf));
    uart_term_col = 0;
    uart_term_row = 0;

    current_screen = SCREEN_MAIN_MENU;
    screens[SCREEN_MAIN_MENU].enter();
}

void Menu_Run(void)
{
    UartTerm_PollRx();
    screens[current_screen].handle_input();
}
