#include <stdint.h>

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
void GPIO_WritePort(GPIO_TYPEDEF *port, uint16_t value)
{
    port->ODR = value;
}

uint16_t GPIO_ReadPort(GPIO_TYPEDEF *port)
{
    return (uint16_t)port->IDR;
}
int main(void)
{
    GPIO_CONFIG gpio;

    gpio.port  = GPIOA;
    gpio.mode  = GPIO_OUTPUT_PP;
    gpio.speed = GPIO_SPEED_2MHz;

    for(uint8_t i = 0; i < 16; i++)
    {
        gpio.pin = i;
        GPIO_INIT(&gpio);
    }

    GPIO_WritePort(GPIOA, 0xAAAA);

    while(1)
    {
    }
}
