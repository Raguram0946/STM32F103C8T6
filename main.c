#include <stdint.h>

/**************** RCC ****************/
#define RCC_BASE        0x40021000

#define RCC_APB2ENR     (*(volatile uint32_t *)(RCC_BASE + 0x18))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x1C))

/**************** GPIOA **************/
#define GPIOA_BASE      0x40010800
#define GPIOA_CRL       (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_CRH       (*(volatile uint32_t *)(GPIOA_BASE + 0x04))

/**************** GPIOB **************/
#define GPIOB_BASE      0x40010C00
#define GPIOB_CRL       (*(volatile uint32_t *)(GPIOB_BASE + 0x00))

/**************** USART1 *************/
#define USART1_BASE     0x40013800

#define USART1_SR       (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART1_DR       (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART1_BRR      (*(volatile uint32_t *)(USART1_BASE + 0x08))
#define USART1_CR1      (*(volatile uint32_t *)(USART1_BASE + 0x0C))

/**************** I2C1 ***************/
#define I2C1_BASE       0x40005400

#define I2C1_CR1        (*(volatile uint32_t *)(I2C1_BASE + 0x00))
#define I2C1_CR2        (*(volatile uint32_t *)(I2C1_BASE + 0x04))
#define I2C1_OAR1       (*(volatile uint32_t *)(I2C1_BASE + 0x08))
#define I2C1_DR         (*(volatile uint32_t *)(I2C1_BASE + 0x10))
#define I2C1_SR1        (*(volatile uint32_t *)(I2C1_BASE + 0x14))
#define I2C1_SR2        (*(volatile uint32_t *)(I2C1_BASE + 0x18))
#define I2C1_CCR        (*(volatile uint32_t *)(I2C1_BASE + 0x1C))
#define I2C1_TRISE      (*(volatile uint32_t *)(I2C1_BASE + 0x20))

/*************** BMP280 **************/
#define BMP280_ADDR     0x76

/*************** Delay ***************/
void delay(uint32_t d)
{
    while(d--);
}

/*************** UART ****************/
void UART_SendChar(char c)
{
    while(!(USART1_SR & (1<<7)));
    USART1_DR = c;
}

void UART_SendString(char *s)
{
    while(*s)
    {
        UART_SendChar(*s++);
    }
}

/************ UART INIT **************/
void UART1_Init()
{
    RCC_APB2ENR |= (1<<2);      //GPIOA
    RCC_APB2ENR |= (1<<14);     //USART1

    GPIOA_CRH &= ~(0xF<<4);
    GPIOA_CRH |=  (0xB<<4);     //PA9 AF Push Pull 50MHz

    USART1_BRR = 0x341;          //115200 @8MHz

    USART1_CR1 |= (1<<13);      //UE
    USART1_CR1 |= (1<<3);       //TE
}

/************* I2C INIT **************/
void I2C1_Init()
{
    RCC_APB2ENR |= (1<<3);      //GPIOB
    RCC_APB1ENR |= (1<<21);     //I2C1

    GPIOB_CRL &= ~((0xF<<24)|(0xF<<28));

    GPIOB_CRL |= (0xF<<24);     //PB6 AF Open Drain
    GPIOB_CRL |= (0xF<<28);     //PB7 AF Open Drain

    I2C1_CR1 &= ~(1<<0);

    I2C1_CR2 = 8;               //8MHz

    I2C1_CCR = 40;              //100kHz

    I2C1_TRISE = 9;

    I2C1_CR1 |= (1<<0);
}
/**************** I2C LOW LEVEL ****************/

void I2C_Start(void)
{
    I2C1_CR1 |= (1<<8);              // START

    while(!(I2C1_SR1 & (1<<0)));     // Wait SB

    (void)I2C1_SR1;                  // SB cleared after DR write
}

void I2C_Stop(void)
{
    I2C1_CR1 |= (1<<9);
}

void I2C_SendAddress(uint8_t address)
{
    I2C1_DR = address;

    while(!(I2C1_SR1 & (1<<1)));     // ADDR

    (void)I2C1_SR1;
    (void)I2C1_SR2;                  // Clear ADDR
}

void I2C_Write(uint8_t data)
{
    while(!(I2C1_SR1 & (1<<7)));     // TXE

    I2C1_DR = data;

    while(!(I2C1_SR1 & (1<<2)));     // BTF
}

uint8_t I2C_ReadAck(void)
{
    I2C1_CR1 |= (1<<10);             // ACK

    while(!(I2C1_SR1 & (1<<6)));     // RXNE

    return I2C1_DR;
}

uint8_t I2C_ReadNack(void)
{
    I2C1_CR1 &= ~(1<<10);            // NACK

    I2C_Stop();

    while(!(I2C1_SR1 & (1<<6)));

    return I2C1_DR;
}
uint8_t BMP280_ReadReg(uint8_t reg)
{
    uint8_t value;

    I2C_Start();

    I2C_SendAddress(BMP280_ADDR<<1);

    I2C_Write(reg);

    I2C_Start();

    I2C_SendAddress((BMP280_ADDR<<1)|1);

    value = I2C_ReadNack();

    return value;
}
void BMP280_WriteReg(uint8_t reg, uint8_t value)
{
    I2C_Start();

    I2C_SendAddress(BMP280_ADDR<<1);

    I2C_Write(reg);

    I2C_Write(value);

    I2C_Stop();
}
void BMP280_ReadBytes(uint8_t reg, uint8_t *buf, uint8_t len)
{
    I2C_Start();

    I2C_SendAddress(BMP280_ADDR<<1);

    I2C_Write(reg);

    I2C_Start();

    I2C_SendAddress((BMP280_ADDR<<1)|1);

    while(len>1)
    {
        *buf++ = I2C_ReadAck();
        len--;
    }

    *buf = I2C_ReadNack();
}
uint16_t dig_T1;
int16_t  dig_T2;
int16_t  dig_T3;

uint16_t dig_P1;
int16_t  dig_P2;
int16_t  dig_P3;
int16_t  dig_P4;
int16_t  dig_P5;
int16_t  dig_P6;
int16_t  dig_P7;
int16_t  dig_P8;
int16_t  dig_P9;

int32_t t_fine;
void BMP280_ReadCalibration(void)
{
    uint8_t d[24];

    BMP280_ReadBytes(0x88,d,24);

    dig_T1 = d[1]<<8 | d[0];
    dig_T2 = d[3]<<8 | d[2];
    dig_T3 = d[5]<<8 | d[4];

    dig_P1 = d[7]<<8 | d[6];
    dig_P2 = d[9]<<8 | d[8];
    dig_P3 = d[11]<<8 | d[10];
    dig_P4 = d[13]<<8 | d[12];
    dig_P5 = d[15]<<8 | d[14];
    dig_P6 = d[17]<<8 | d[16];
    dig_P7 = d[19]<<8 | d[18];
    dig_P8 = d[21]<<8 | d[20];
    dig_P9 = d[23]<<8 | d[22];
}
//#include <stdint.h>

int32_t adc_T;
int32_t adc_P;
void BMP280_ReadRaw(void)
{
    uint8_t d[6];

    BMP280_ReadBytes(0xF7, d, 6);

    adc_P = ((uint32_t)d[0] << 12) |
            ((uint32_t)d[1] << 4)  |
            (d[2] >> 4);

    adc_T = ((uint32_t)d[3] << 12) |
            ((uint32_t)d[4] << 4)  |
            (d[5] >> 4);
}
int32_t BMP280_Temperature(void)
{
    int32_t var1, var2, T;

    var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) *
             ((int32_t)dig_T2)) >> 11;

    var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) *
              ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) *
              ((int32_t)dig_T3)) >> 14;

    t_fine = var1 + var2;

    T = (t_fine * 5 + 128) >> 8;

    return T;
}
uint32_t BMP280_Pressure(void)
{
    int64_t var1, var2, p;

    var1 = ((int64_t)t_fine) - 128000;

    var2 = var1 * var1 * (int64_t)dig_P6;

    var2 = var2 + ((var1 * (int64_t)dig_P5) << 17);

    var2 = var2 + (((int64_t)dig_P4) << 35);

    var1 = ((var1 * var1 * (int64_t)dig_P3) >> 8) +
           ((var1 * (int64_t)dig_P2) << 12);

    var1 = ((((int64_t)1 << 47) + var1)) *
            ((int64_t)dig_P1) >> 33;

    if (var1 == 0)
        return 0;

    p = 1048576 - adc_P;

    p = (((p << 31) - var2) * 3125) / var1;

    var1 = (((int64_t)dig_P9) *
           (p >> 13) * (p >> 13)) >> 25;

    var2 = (((int64_t)dig_P8) * p) >> 19;

    p = ((p + var1 + var2) >> 8) +
        (((int64_t)dig_P7) << 4);

    return (uint32_t)(p >> 8);
}
void UART_SendInt(int32_t n)
{
    char buf[12];
    int i = 0;

    if(n == 0)
    {
        UART_SendChar('0');
        return;
    }

    if(n < 0)
    {
        UART_SendChar('-');
        n = -n;
    }

    while(n)
    {
        buf[i++] = (n % 10) + '0';
        n /= 10;
    }

    while(i--)
        UART_SendChar(buf[i]);
}
void UART_PrintTemperature(int32_t temp)
{
    UART_SendString("Temperature = ");

    UART_SendInt(temp / 100);

    UART_SendChar('.');

    int32_t frac = temp % 100;
    if(frac < 0) frac = -frac;

    if(frac < 10)
        UART_SendChar('0');

    UART_SendInt(frac);

    UART_SendString(" C\r\n");
}
void UART_PrintPressure(uint32_t pressure)
{
    UART_SendString("Pressure = ");

    UART_SendInt(pressure / 100);

    UART_SendChar('.');

    uint32_t frac = pressure % 100;

    if(frac < 10)
        UART_SendChar('0');

    UART_SendInt(frac);

    UART_SendString(" hPa\r\n\r\n");
}
int main(void)
{
    int32_t temp;
    uint32_t press;

    UART1_Init();

    I2C1_Init();

    delay(100000);

    BMP280_WriteReg(0xF4,0x27);

    BMP280_WriteReg(0xF5,0xA0);

    BMP280_ReadCalibration();

    while(1)
    {
        BMP280_ReadRaw();

        temp = BMP280_Temperature();

        press = BMP280_Pressure();

        UART_PrintTemperature(temp);

        UART_PrintPressure(press);

        delay(800000);
    }
}
