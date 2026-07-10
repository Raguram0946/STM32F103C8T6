/*=========================================================
    spi.h
    STM32F103C8T6
    SPI1 Register Level Driver
=========================================================*/

#ifndef SPI_H
#define SPI_H

#include <stdint.h>
#include "stm32f1xx.h"

/* SPI Functions */

void spi_init(void);
void spi_write(uint8_t data);

#endif
