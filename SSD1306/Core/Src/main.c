#include "gpio.h"
#include "spi.h"



int main(void)
{

    gpio_init();

    spi_init();



    while(1)
    {


        cs_low();


        spi_write(0xAA);


        cs_high();


    }

}
