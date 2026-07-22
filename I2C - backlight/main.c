#include<stdint.h>
//I2C
#define i2c1cr1 (*(volatile uint32_t*)0x40005400)
#define i2c1cr2 (*(volatile uint32_t*)0x40005404)
#define i2c1oar1 (*(volatile uint32_t*)0x40005408)
#define i2c1oar2 (*(volatile uint32_t*)0x4000540c)
#define i2c1dr (*(volatile uint32_t*)0x40005410)
#define i2c1sr1 (*(volatile uint32_t*)0x40005414)
#define i2c1sr2 (*(volatile uint32_t*)0x40005418)
#define i2c1ccr (*(volatile uint32_t*)0x4000541c)
#define i2c1trise (*(volatile uint32_t*)0x40005420)
//RCC
#define APB1ENR (*(volatile uint32_t*)0x4002101c)
#define APB2ENR (*(volatile uint32_t*)0x40021018)
//GPIOB
#define gpiob_crl (*(volatile uint32_t*)0x40010c00)
#define gpiob_crh (*(volatile uint32_t*)0x40010c04)
#define gpiob_idr (*(volatile uint32_t*)0x40010c08)
#define gpiob_odr (*(volatile uint32_t*)0x40010c0c)
#define gpiob_bsrr (*(volatile uint32_t*)0x40010c10)
#define gpiob_brr (*(volatile uint32_t*)0x40010c14)
#define gpiob_lckr (*(volatile uint32_t*)0x40010c18)
//MACRO
#define MASK(n) \
    ((n) >= 32U ? 0xFFFFFFFFU : ((1U << (n)) - 1U))
#define I2C_READ 1U
#define I2C_WRITE 0U
//FUNCTION
void I2C_INIT(void);
void I2C_START(void);
void I2C_STOP(void);
void GPIOB_INIT(void);

void GPIOB_INIT(){
   APB2ENR |=(1U<<3);
   gpiob_crl &= ~(0xFFU<<24);
   gpiob_crl |= (0xFFU<<24);
}

void I2C_INIT(){
	APB1ENR |=(1U<<21);
	i2c1cr1 &= ~(1<<0);
	i2c1cr2 &= ~(MASK(6));
	i2c1cr2 |=8U;
	i2c1ccr &= ~(MASK(12));
	i2c1ccr |= 40U;
	i2c1trise &= ~(MASK(6));
	i2c1trise |= 9U;
	i2c1cr1 |=(1U<<0);
}
void I2C_START(){
	while(i2c1sr2&(1U<<1));
	i2c1cr1 |=(1U<<8);
	while(!(i2c1sr1&(1U<<0)));
}
void I2C_STOP(){
	i2c1cr1 |=(1U<<9);
}
void I2C_SENDADD(uint8_t add,uint8_t wr){
	 i2c1dr = (add<<1)|wr;
	 while(!(i2c1sr1&(1U<<1)));
}
void I2C_WRITEBYTE(uint8_t data){
	while(!(i2c1sr1&(1U<<7)));
	i2c1dr = data;
}
uint8_t I2C_READBYTE(){
	while(!(i2c1sr1&(1U<<6)));
	return i2c1dr;
}
void I2C_CLEAR(){
	(void)i2c1sr1;
	(void)i2c1sr2;
}
uint8_t I2C_READREG(uint8_t slave,uint8_t addr){
	uint8_t data;
	I2C_START();
	I2C_SENDADD(slave,I2C_WRITE);
	I2C_CLEAR();
	I2C_WRITEBYTE(addr);
	while (!(i2c1sr1 & (1U << 2)));
	I2C_START();
	I2C_SENDADD(slave,I2C_READ);
	i2c1cr1 &= ~(1U << 10);
	I2C_CLEAR();
	data=I2C_READBYTE();
	I2C_STOP();
	i2c1cr1 |= (1U << 10);
	return (uint8_t)data;
}
void I2C_WRITEREG(uint8_t slave,uint8_t reg,uint8_t data){
	I2C_START();
	I2C_SENDADD(slave,I2C_WRITE);
	I2C_CLEAR();
	I2C_WRITEBYTE(reg);
	while(!(i2c1sr1&(1U<<2)));
	I2C_WRITEBYTE(data);
	while (!(i2c1sr1 & (1U << 2)));
	I2C_STOP();
}
