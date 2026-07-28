#include <stdint.h>
#include <button.h>
#include <tim.h>
#include<uart.h>
#include<ringbuf.h>
/*----------------------------------------------------------
    GPIO Register Structure
----------------------------------------------------------*/

typedef struct
{
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;

} GPIO_TYPEDEF;


/*----------------------------------------------------------
    Base Addresses
----------------------------------------------------------*/

#define GPIOA_BASE     0x40010800UL
#define GPIOB_BASE     0x40010C00UL
#define GPIOC_BASE     0x40011000UL


#define GPIOA ((GPIO_TYPEDEF *)GPIOA_BASE)
#define GPIOB ((GPIO_TYPEDEF *)GPIOB_BASE)
#define GPIOC ((GPIO_TYPEDEF *)GPIOC_BASE)


#define APB2ENR (*(volatile uint32_t *)0x40021018)


/*----------------------------------------------------------
    Pin Definitions
----------------------------------------------------------*/

#define GPIO_PIN_0     0
#define GPIO_PIN_1     1
#define GPIO_PIN_2     2
#define GPIO_PIN_3     3
#define GPIO_PIN_4     4
#define GPIO_PIN_5     5
#define GPIO_PIN_6     6
#define GPIO_PIN_7     7
#define GPIO_PIN_8     8
#define GPIO_PIN_9     9
#define GPIO_PIN_10    10
#define GPIO_PIN_11    11
#define GPIO_PIN_12    12
#define GPIO_PIN_13    13
#define GPIO_PIN_14    14
#define GPIO_PIN_15    15
/*-----------------------------------------------
    FOR SPI
 ------------------------------------------------------*/
void keyboard_drawtext(void);
#define SPI_CR1 (*(volatile uint32_t *)0x40013000)
#define SPI_SR (*(volatile uint32_t *)0x40013008)
#define SPI_DR (*(volatile uint32_t *)0x4001300C)
#define DC 3
#define CS 4
#define RES 2
#define SYST_CSR   (*(volatile uint32_t *)0xE000E010)
#define SYST_RVR   (*(volatile uint32_t *)0xE000E014)
#define SYST_CVR   (*(volatile uint32_t *)0xE000E018)
#define textbuffersize 32
static uint8_t buffer[1024];
static uint8_t cursor_row=0;
static uint8_t cursor_col=0;
static char textbuffer[textbuffersize];
static uint8_t textlength=0;

/*----------------------------------------------------------
    GPIO Modes
----------------------------------------------------------*/

typedef enum
{
    GPIO_INPUT_ANALOG = 0,
    GPIO_INPUT_FLOAT,
    GPIO_INPUT_PULL,
    GPIO_OUTPUT_PP,
    GPIO_OUTPUT_OD,
    GPIO_OUTPUT_AF_PP,
    GPIO_OUTPUT_AF_OD

} GPIO_MODE;


/*----------------------------------------------------------
    GPIO Speed
----------------------------------------------------------*/

typedef enum
{
    GPIO_SPEED_10MHz = 1,
    GPIO_SPEED_2MHz,
    GPIO_SPEED_50MHz

} GPIO_SPEED;


/*----------------------------------------------------------
    GPIO Configuration Structure
----------------------------------------------------------*/

typedef struct
{
    GPIO_TYPEDEF *port;
    uint8_t pin;
    GPIO_MODE mode;
    GPIO_SPEED speed;

} GPIO_CONFIG;


/*----------------------------------------------------------
    Enable GPIO Clock
----------------------------------------------------------*/

static void GPIO_INITCLK(GPIO_TYPEDEF *port)
{
    if(port == GPIOA)
    {
        APB2ENR |= (1 << 2);
    }

    else if(port == GPIOB)
    {
        APB2ENR |= (1 << 3);
    }

    else if(port == GPIOC)
    {
        APB2ENR |= (1 << 4);
    }
}


/*----------------------------------------------------------
    Convert GPIO Mode
----------------------------------------------------------*/

static uint8_t GPIO_ModeConfig(GPIO_MODE mode)
{
    switch(mode)
    {
        case GPIO_INPUT_ANALOG:
            return 0x0;

        case GPIO_INPUT_FLOAT:
            return 0x4;

        case GPIO_INPUT_PULL:
            return 0x8;

        case GPIO_OUTPUT_PP:
            return 0x0;

        case GPIO_OUTPUT_OD:
            return 0x4;

        case GPIO_OUTPUT_AF_PP:
            return 0x8;

        case GPIO_OUTPUT_AF_OD:
            return 0xC;

        default:
            return 0x0;
    }
}


/*----------------------------------------------------------
    GPIO Initialization
----------------------------------------------------------*/

void GPIO_INIT(GPIO_CONFIG *config)
{
    uint8_t pin = config->pin;

    uint8_t config_bits;

    GPIO_INITCLK(config->port);

    /* MODE bits */

    if(config->mode >= GPIO_OUTPUT_PP)
    {
        config_bits = config->speed;
    }
    else
    {
        config_bits = 0;
    }

    /* Add CNF bits */

    config_bits |= GPIO_ModeConfig(config->mode);

    /* Configure Register */

    if(pin < 8)
    {
        config->port->CRL &= ~(0xF << (pin * 4));

        config->port->CRL |= (config_bits << (pin * 4));
    }
    else
    {
        pin -= 8;

        config->port->CRH &= ~(0xF << (pin * 4));

        config->port->CRH |= (config_bits << (pin * 4));
    }
}
void GPIO_WRITEPIN(GPIO_TYPEDEF *port,uint8_t state,uint8_t pin){
	if(state){
		port->BSRR = (1<<pin);
	}
	else{
		port->BRR = (1<<pin);
	}
}
uint8_t GPIO_READPIN(GPIO_TYPEDEF *port,uint8_t pin){
	return (port->IDR & (1U << pin)) ? 1 : 0;
}
void GPIO_WritePort(GPIO_TYPEDEF *port, uint16_t value)
{
    port->ODR = value;
}

uint16_t GPIO_ReadPort(GPIO_TYPEDEF *port)
{
    return (uint16_t)port->IDR;
}
void DELAY(uint32_t ms)
{
    while(ms--)
    {
        SYST_RVR = 7999;      // Count 8000 clocks

        SYST_CVR = 0;         // Clear current value

        SYST_CSR = (1<<2) | (1<<0);   // CPU clock + Enable

        while(!(SYST_CSR & (1<<16))); // Wait until COUNTFLAG = 1

        SYST_CSR = 0;         // Stop SysTick
    }
}
void SPI_INIT(){
	GPIO_CONFIG output;
	output.port=GPIOA;
	output.pin=RES;
	output.mode=GPIO_OUTPUT_PP;
	output.speed = GPIO_SPEED_2MHz;
	GPIO_INIT(&output);
	output.pin=DC;
	output.mode=GPIO_OUTPUT_PP;
	output.speed = GPIO_SPEED_2MHz;
	GPIO_INIT(&output);
	output.pin=CS;
	output.mode=GPIO_OUTPUT_PP;
	output.speed = GPIO_SPEED_2MHz;
	GPIO_INIT(&output);
	output.pin=5;
	output.mode=GPIO_OUTPUT_AF_PP;
	output.speed=GPIO_SPEED_50MHz;
	GPIO_INIT(&output);
	output.pin=7;
	output.mode=GPIO_OUTPUT_AF_PP;
	output.speed=GPIO_SPEED_50MHz;
	GPIO_INIT(&output);
	APB2ENR |=(1<<12);
	SPI_CR1 = 0;
	SPI_CR1 |=(1<<2);
	SPI_CR1 |=(1<<8);
	SPI_CR1 |=(1<<9);
	SPI_CR1 |= (3<<3);
	SPI_CR1 |=(1<<6);
}
void SPI_WRITEBYTE(uint8_t data){
     while(!(SPI_SR&(1<<1)));
        SPI_DR=data;
     while(SPI_SR&(1<<7));

}
void OLED_COMMAND(uint8_t command){
	GPIO_WRITEPIN(GPIOA,0,DC);
	GPIO_WRITEPIN(GPIOA,0,CS);
	SPI_WRITEBYTE(command);
	GPIO_WRITEPIN(GPIOA,1,CS);
}
void OLED_DATA(uint8_t data){
	GPIO_WRITEPIN(GPIOA,1,DC);
	GPIO_WRITEPIN(GPIOA,0,CS);
	SPI_WRITEBYTE(data);
	GPIO_WRITEPIN(GPIOA,1,CS);
}
void OLED_RESET(){
	GPIO_WRITEPIN(GPIOA,0,RES);
	DELAY(10);
	GPIO_WRITEPIN(GPIOA,1,RES);
	DELAY(10);
}
void OLED_INIT(void)
{
    OLED_RESET();

    OLED_COMMAND(0xAE);

    OLED_COMMAND(0xD5);
    OLED_COMMAND(0x80);

    OLED_COMMAND(0xA8);
    OLED_COMMAND(0x3F);

    OLED_COMMAND(0xD3);
    OLED_COMMAND(0x00);

    OLED_COMMAND(0x40);

    OLED_COMMAND(0x8D);
    OLED_COMMAND(0x14);

    OLED_COMMAND(0x20);
    OLED_COMMAND(0x00);

    OLED_COMMAND(0xA1);

    OLED_COMMAND(0xC8);

    OLED_COMMAND(0xDA);
    OLED_COMMAND(0x12);

    OLED_COMMAND(0x81);
    OLED_COMMAND(0xCF);

    OLED_COMMAND(0xD9);
    OLED_COMMAND(0xF1);

    OLED_COMMAND(0xDB);
    OLED_COMMAND(0x40);

    OLED_COMMAND(0xA4);

    OLED_COMMAND(0xA6);

    OLED_COMMAND(0xAF);
}
void OLED_UPDATE(){
	uint8_t page;
	uint8_t col;

	for(page=0;page<8;page++){
		OLED_COMMAND(0xB0+page);
		OLED_COMMAND(0x00);
		OLED_COMMAND(0x10);
		for(col=0;col<128;col++){
			OLED_DATA(buffer[page*128+col]);
		}
	}
}
void OLED_CLEAR(void)
{
    uint8_t page;
    uint8_t col;

    for(page = 0; page < 8; page++)
    {
        for(col = 0; col < 128; col++)
        {
            buffer[(page * 128) + col] = 0x00;
        }
    }
}
void OLED_DRAW(uint8_t x,uint8_t y,uint8_t color){
	uint8_t page;
	uint8_t bit;
	uint16_t index;
	if(x >= 128 || y >= 64)
	    return;
	page = y/8;
	bit = y%8;
    index = (page*128+x);
    if(color){
            buffer[index]|=(1<<bit);
    }
    else{
    	    buffer[index]&=~(1<<bit);
    }
}
void OLED_HLINE(uint8_t x0,uint8_t x1,uint8_t y,uint8_t color){
	for(uint8_t x=x0;x<=x1;x++){
		OLED_DRAW(x,y,color);
	}
}
void OLED_VLINE(uint8_t y0,uint8_t y1,uint8_t x,uint8_t color){
	for(uint8_t y=y0;y<=y1;y++){
		OLED_DRAW(x,y,color);
	}
}
void OLED_FILLRECT(uint8_t x0,
                   uint8_t y0,
                   uint8_t x1,
                   uint8_t y1,
                   uint8_t color){
    uint8_t y;

    for(y = y0; y <= y1; y++)
    {
        OLED_HLINE(x0, x1, y, color);
    }
}
const uint8_t Font5x8[][5] =
{
/* SPACE */
{0x00,0x00,0x00,0x00,0x00}, // 32

/* ! " # $ % & ' */
{0x00,0x00,0x5F,0x00,0x00},
{0x00,0x07,0x00,0x07,0x00},
{0x14,0x7F,0x14,0x7F,0x14},
{0x24,0x2A,0x7F,0x2A,0x12},
{0x23,0x13,0x08,0x64,0x62},
{0x36,0x49,0x55,0x22,0x50},
{0x00,0x05,0x03,0x00,0x00},

/* ( ) * + , - . / */
{0x00,0x1C,0x22,0x41,0x00},
{0x00,0x41,0x22,0x1C,0x00},
{0x14,0x08,0x3E,0x08,0x14},
{0x08,0x08,0x3E,0x08,0x08},
{0x00,0x50,0x30,0x00,0x00},
{0x08,0x08,0x08,0x08,0x08},
{0x00,0x60,0x60,0x00,0x00},
{0x20,0x10,0x08,0x04,0x02},

/* 0-9 */
{0x3E,0x51,0x49,0x45,0x3E}, //0
{0x00,0x42,0x7F,0x40,0x00}, //1
{0x42,0x61,0x51,0x49,0x46}, //2
{0x21,0x41,0x45,0x4B,0x31}, //3
{0x18,0x14,0x12,0x7F,0x10}, //4
{0x27,0x45,0x45,0x45,0x39}, //5
{0x3C,0x4A,0x49,0x49,0x30}, //6
{0x01,0x71,0x09,0x05,0x03}, //7
{0x36,0x49,0x49,0x49,0x36}, //8
{0x06,0x49,0x49,0x29,0x1E}, //9

/* : ; < = > ? @ */
{0x00,0x36,0x36,0x00,0x00},
{0x00,0x56,0x36,0x00,0x00},
{0x08,0x14,0x22,0x41,0x00},
{0x14,0x14,0x14,0x14,0x14},
{0x00,0x41,0x22,0x14,0x08},
{0x02,0x01,0x51,0x09,0x06},
{0x32,0x49,0x79,0x41,0x3E},

/* A-Z */
{0x7E,0x11,0x11,0x11,0x7E}, //A
{0x7F,0x49,0x49,0x49,0x36}, //B
{0x3E,0x41,0x41,0x41,0x22}, //C
{0x7F,0x41,0x41,0x22,0x1C}, //D
{0x7F,0x49,0x49,0x49,0x41}, //E
{0x7F,0x09,0x09,0x09,0x01}, //F
{0x3E,0x41,0x49,0x49,0x7A}, //G
{0x7F,0x08,0x08,0x08,0x7F}, //H
{0x00,0x41,0x7F,0x41,0x00}, //I
{0x20,0x40,0x41,0x3F,0x01}, //J
{0x7F,0x08,0x14,0x22,0x41}, //K
{0x7F,0x40,0x40,0x40,0x40}, //L
{0x7F,0x02,0x0C,0x02,0x7F}, //M
{0x7F,0x04,0x08,0x10,0x7F}, //N
{0x3E,0x41,0x41,0x41,0x3E}, //O
{0x7F,0x09,0x09,0x09,0x06}, //P
{0x3E,0x41,0x51,0x21,0x5E}, //Q
{0x7F,0x09,0x19,0x29,0x46}, //R
{0x46,0x49,0x49,0x49,0x31}, //S
{0x01,0x01,0x7F,0x01,0x01}, //T
{0x3F,0x40,0x40,0x40,0x3F}, //U
{0x1F,0x20,0x40,0x20,0x1F}, //V
{0x7F,0x20,0x18,0x20,0x7F}, //W
{0x63,0x14,0x08,0x14,0x63}, //X
{0x03,0x04,0x78,0x04,0x03}, //Y
{0x61,0x51,0x49,0x45,0x43},//Z
/* a-z */

{0x20,0x54,0x54,0x54,0x78}, // a
{0x7F,0x48,0x44,0x44,0x38}, // b
{0x38,0x44,0x44,0x44,0x20}, // c
{0x38,0x44,0x44,0x48,0x7F}, // d
{0x38,0x54,0x54,0x54,0x18}, // e
{0x08,0x7E,0x09,0x01,0x02}, // f
{0x0C,0x52,0x52,0x52,0x3E}, // g
{0x7F,0x08,0x04,0x04,0x78}, // h
{0x00,0x44,0x7D,0x40,0x00}, // i
{0x20,0x40,0x44,0x3D,0x00}, // j
{0x7F,0x10,0x28,0x44,0x00}, // k
{0x00,0x41,0x7F,0x40,0x00}, // l
{0x7C,0x04,0x18,0x04,0x78}, // m
{0x7C,0x08,0x04,0x04,0x78}, // n
{0x38,0x44,0x44,0x44,0x38}, // o
{0x7C,0x14,0x14,0x14,0x08}, // p
{0x08,0x14,0x14,0x18,0x7C}, // q
{0x7C,0x08,0x04,0x04,0x08}, // r
{0x48,0x54,0x54,0x54,0x20}, // s
{0x04,0x3F,0x44,0x40,0x20}, // t
{0x3C,0x40,0x40,0x20,0x7C}, // u
{0x1C,0x20,0x40,0x20,0x1C}, // v
{0x3C,0x40,0x30,0x40,0x3C}, // w
{0x44,0x28,0x10,0x28,0x44}, // x
{0x0C,0x50,0x50,0x50,0x3C}, // y
{0x44,0x64,0x54,0x4C,0x44}  // z
};
uint8_t FONT_INDEX(char c)
{
    if(c >= 32 && c <= 122)
    {
        return c - 32;
    }

    return 0;   // space
}
void OLED_DRAWCHAR(uint8_t x,uint8_t y,char c,uint8_t color){
	uint8_t row;
	uint8_t col;
	uint8_t index;
    uint8_t data;

	index=FONT_INDEX(c);

    for(col = 0; col < 5; col++)
    {
        data = Font5x8[index][col];

        for(row = 0; row < 8; row++)
        {
            if(data & (1 << row))
            {
                OLED_DRAW(x + col, y + row, color);
            }
        }
    }

}
void OLED_DRAWSTR(uint8_t x,uint8_t y,char *str,uint8_t color){
	while(*str){
		OLED_DRAWCHAR(x,y,*str,color);
		str++;
		x+=6;
	}
}

static char keyboard[4][10]={

	    {'A','B','C','D','E','F','G','H','I','J'},
	    {'K','L','M','N','O','P','Q','R','S','T'},
	    {'U','V','W','X','Y','Z','0','1','2','3'},
	    {'4','5','6','7','8','9','>','s','_','.'}
};
void keyboard_init(void){
	cursor_row=0;
	cursor_col=0;
    textlength=0;
    textbuffer[0]='\0';
}
typedef struct{
	uint8_t startx;
	uint8_t starty;
	uint8_t keyheight;
	uint8_t keywidth;
}keyboard_config;

keyboard_config keycfg={
	.startx=0,
	.starty=16,
	.keyheight=12,
	.keywidth=12
};

void keyboard_draw(uint8_t row,uint8_t col){


uint8_t x = keycfg.startx+(col*keycfg.keywidth);
uint8_t y = keycfg.starty+(row*keycfg.keyheight);

char key = keyboard[row][col];

  if(row==cursor_row&&col==cursor_col){
        //highlight
	  OLED_FILLRECT(
	         x,
	         y,
	         x + keycfg.keywidth - 1,
	         y + keycfg.keyheight - 1,
	         1
	     );

	     OLED_DRAWCHAR(x + 3, y + 2, key, 0);

  }
  else{
	//normal
	    OLED_DRAWCHAR(x + 3, y + 2, key, 1);

    }

}
void keyboardall(){
	for(uint8_t row=0;row<4;row++){
		for(uint8_t col=0;col<10;col++){
			keyboard_draw(row,col);
		}
	}
}
void keyboardscreen(){
	OLED_CLEAR();
	keyboard_drawtext();
	keyboardall();
	OLED_UPDATE();
}
void keyboard_drawtext( )
{
    OLED_FILLRECT(0,0,127,14,1);

    OLED_DRAWSTR(2,4,"TEXT:",0);

    OLED_DRAWSTR(40,4,textbuffer,0);
}
void keyboard_addchar(char c){

	if(textlength<31){                                              //change buffer here also
	      textbuffer[textlength]=c;
	      textlength++;
	      textbuffer[textlength]='\0';
	}
}
void keyboard_backspace(void)
{
    if(textlength > 0)
    {
        textlength--;

        textbuffer[textlength] = '\0';
    }
}
void keyboard_select(void)
{
    char ch = keyboard[cursor_row][cursor_col];

    if(ch == '>')
    {
        keyboard_backspace();
    }
    else if(ch == 's')
    {
        keyboard_addchar(' ');
    }
    else if(ch == '_')
    {
        /* Finished typing */
        return;
    }
    else
    {
        keyboard_addchar(ch);
    }

    keyboardscreen();
}
void keyboard_nextcolumn(void)
{
    if(cursor_col < 9)
        cursor_col++;
    else
        cursor_col = 0;

    keyboardscreen();
}
void keyboard_left(void)
{
    if(cursor_col > 0)
        cursor_col--;
    else
        cursor_col = 9;
    keyboardscreen();
}

void keyboard_right(void)
{
    if(cursor_col < 9)
        cursor_col++;
    else
        cursor_col = 0;
    keyboardscreen();
}

void keyboard_up(void)
{
    if(cursor_row > 0)
        cursor_row--;
    else
        cursor_row = 3;
    keyboardscreen();
}

void keyboard_down(void)
{
    if(cursor_row < 3)
        cursor_row++;
    else
        cursor_row = 0;
    keyboardscreen();
}

static char *menu[]={
		"UART",
		"SPI",
		"I2C"
};
uint8_t menucursor=0;
static uint8_t menucount =3;
void menudraw(void)
{
    OLED_CLEAR();

    /* Title */
    OLED_DRAWSTR(25, 0, "MAIN MENU", 1);

    /* Menu Items */
    for(uint8_t i = 0; i < menucount; i++)
    {
        if(i == menucursor)
            OLED_DRAWCHAR(0, 16 + (i * 20), '>', 1);
        else
            OLED_DRAWCHAR(0, 16 + (i * 20), ' ', 1);

        OLED_DRAWSTR(10, 16 + (i * 20), menu[i], 1);
    }

    OLED_UPDATE();
}
void menuup(void)
{
    if(menucursor == 0)
        menucursor = menucount - 1;
    else
        menucursor--;
}

void menudown(void)
{
    if(menucursor == menucount - 1)
        menucursor = 0;
    else
        menucursor++;
}
static char *uartpart[]={
	  "UART TX",
	  "UART RX"
};
uint8_t uartcount = 2;
uint8_t uartcursor=0;
typedef enum
{
    SCREEN_MAIN,
    SCREEN_UART,
    SCREEN_KEYBOARD
} SCREEN;

SCREEN CurrentScreen = SCREEN_MAIN;
void uart_menu(){
	OLED_CLEAR();
	OLED_DRAWSTR(25,0,"UART MENU",1);
	for(uint8_t i=0;i<uartcount;i++){
		if(i==uartcursor){
			OLED_DRAWCHAR(0,16+(i*20),'>',1);
		}
		else{
			OLED_DRAWCHAR(0,16+(i*20),' ',1);
		}
		OLED_DRAWSTR(10,16+(i*20),uartpart[i],1);
	}
	 OLED_UPDATE();
}
void uartup(){
	if(uartcursor==0)
		uartcursor=uartcount-1;
	else
		uartcursor--;
}
void uartdown(){
	if(uartcursor==0)
		uartcursor=uartcount-1;
	else
		uartcursor++;
}
int main(void)
{
    SPI_INIT();
    OLED_INIT();

    TIM_Init();
    Button_Init();

    menudraw();
    while(1)
    {
        switch(CurrentScreen)
        {
            case SCREEN_MAIN:

                if(Button_GetEvent(BUTTON_UP))
                {
                    menuup();
                    menudraw();
                }

                if(Button_GetEvent(BUTTON_DOWN))
                {
                    menudown();
                    menudraw();
                }

                if(Button_GetEvent(BUTTON_OK))
                {
                    CurrentScreen = SCREEN_UART;
                    uart_menu();
                }

                break;

            case SCREEN_UART:

                if(Button_GetEvent(BUTTON_UP))
                {
                    uartup();
                    uart_menu();
                }

                if(Button_GetEvent(BUTTON_DOWN))
                {
                    uartdown();
                    uart_menu();
                }

                if(Button_GetEvent(BUTTON_OK))
                {
                    keyboard_init();
                    keyboardscreen();

                    CurrentScreen = SCREEN_KEYBOARD;
                }

                if(Button_GetEvent(BUTTON_LEFT))
                {
                    CurrentScreen = SCREEN_MAIN;
                    menudraw();
                }

                break;

            case SCREEN_KEYBOARD:

                if(Button_GetEvent(BUTTON_UP))
                    keyboard_up();

                if(Button_GetEvent(BUTTON_DOWN))
                    keyboard_down();

                if(Button_GetEvent(BUTTON_LEFT))
                    keyboard_left();

                if(Button_GetEvent(BUTTON_RIGHT))
                    keyboard_right();

                if(Button_GetEvent(BUTTON_OK))
                    keyboard_select();

                /* Exit keyboard */

                if(Button_GetEvent(BUTTON_LEFT))
                {
                    CurrentScreen = SCREEN_UART;
                    uart_menu();
                }

                break;
        }
    }
}

