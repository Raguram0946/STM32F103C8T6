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

	i2c1cr1 |=(1U<<8);
	while(!(i2c1sr1&(1U<<0)));
}
void I2C_STOP(){
	i2c1cr1 |=(1U<<9);
}
void I2C_SENDADD(uint8_t address, uint8_t direction)
{
    /* Send 7-bit address + R/W bit */
    i2c1dr = (address << 1) | direction;

    /* Wait until address is acknowledged */
    while (!(i2c1sr1 & (1U << 1)))
    {
        /* Check for Acknowledge Failure (NACK) */
        if (i2c1sr1 & (1U << 10))
        {
            /* Clear AF flag */
            i2c1sr1 &= ~(1U << 10);

            /* Generate STOP */
            I2C_STOP();

            return;
        }
    }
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
uint8_t I2C_READREG(uint8_t slave, uint8_t reg)
{
    uint8_t data;

    /* Write register address */
    I2C_START();

    I2C_SENDADD(slave, I2C_WRITE);

    I2C_CLEAR();

    I2C_WRITEBYTE(reg);

    while (!(i2c1sr1 & (1U << 2)));      // Wait for BTF

    /* Repeated START */
    I2C_START();

    I2C_SENDADD(slave, I2C_READ);

    while (!(i2c1sr1 & (1U << 1)));      // Wait for ADDR

    /* Single byte reception */
    i2c1cr1 &= ~(1U << 10);              // ACK = 0

    I2C_CLEAR();                         // Clear ADDR

    I2C_STOP();                          // STOP before reading

    while (!(i2c1sr1 & (1U << 6)));      // Wait RXNE

    data = (uint8_t)i2c1dr;

    i2c1cr1 |= (1U << 10);               // ACK = 1

    return data;
}
void I2C_WRITEREG(uint8_t slave, uint8_t reg, uint8_t data)
{
    I2C_START();

    I2C_SENDADD(slave, I2C_WRITE);

    I2C_CLEAR();

    I2C_WRITEBYTE(reg);

    while (!(i2c1sr1 & (1U << 2)));      // BTF

    I2C_WRITEBYTE(data);

    while (!(i2c1sr1 & (1U << 2)));      // Last byte transmitted

    I2C_STOP();
}



#define BMP280_ADDR 0x76U

typedef struct
{
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;

    int32_t  t_fine;

}BMP280_t;

extern BMP280_t bmp;

void BMP280_Init(void);

float BMP280_ReadTemperature(void);

extern uint8_t I2C_READREG(uint8_t slave,uint8_t reg);
extern void I2C_WRITEREG(uint8_t slave,uint8_t reg,uint8_t data);

BMP280_t bmp;
static uint16_t Read16(uint8_t reg)
{
    uint8_t l = I2C_READREG(BMP280_ADDR,reg);
    uint8_t h = I2C_READREG(BMP280_ADDR,reg+1);

    return ((uint16_t)h<<8)|l;
}

static int16_t ReadS16(uint8_t reg)
{
    return (int16_t)Read16(reg);
}
void BMP280_Init(void)
{
    bmp.dig_T1 = Read16(0x88);

    bmp.dig_T2 = ReadS16(0x8A);

    bmp.dig_T3 = ReadS16(0x8C);

    I2C_WRITEREG(BMP280_ADDR,0xF4,0x27);

    I2C_WRITEREG(BMP280_ADDR,0xF5,0x00);
}
static int32_t ReadRawTemp(void)
{
    uint8_t msb  = I2C_READREG(BMP280_ADDR,0xFA);

    uint8_t lsb  = I2C_READREG(BMP280_ADDR,0xFB);

    uint8_t xlsb = I2C_READREG(BMP280_ADDR,0xFC);

    return ((int32_t)msb<<12)|
           ((int32_t)lsb<<4)|
           ((int32_t)xlsb>>4);
}
float BMP280_ReadTemperature(void)
{
    int32_t adc_T;

    int32_t var1;

    int32_t var2;

    adc_T = ReadRawTemp();

    var1 =
    ((((adc_T>>3)-((int32_t)bmp.dig_T1<<1)))
      *((int32_t)bmp.dig_T2))>>11;

    var2 =
    (((((adc_T>>4)-((int32_t)bmp.dig_T1))
     *((adc_T>>4)-((int32_t)bmp.dig_T1)))>>12)
     *((int32_t)bmp.dig_T3))>>14;

    bmp.t_fine = var1 + var2;

    int32_t T =
    (bmp.t_fine*5+128)>>8;

    return T/100.0f;
}
int main(void)
{
    GPIOB_INIT();

    I2C_INIT();



    BMP280_Init();

    while(1)
    {
        float t;

        t = BMP280_ReadTemperature();



    }
}
