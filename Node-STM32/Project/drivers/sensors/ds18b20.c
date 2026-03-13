#include "ds18b20.h"
#include "systick.h"
#include "common.h"
// DS18B20 driver functions
// ALIENTEK
//2010/6/17

static GPIO_InitTypeDef GPIO_InitStructure;

// IO direction setup
#define DS18B20_IO_IN() do{GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);}while(0)
#define DS18B20_IO_OUT() do{GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_OD;GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);}while(0)
//// IO helper functions
#define   DS18B20_DQ_OUT(x) GPIO_WriteBit(DS18B20_PORT, DS18B20_PIN, (x))
#define   DS18B20_DQ_IN() GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN)

// Reset DS18B20
void DS18B20_Rst(void)
{
    DS18B20_IO_OUT(); //SET PA0 OUTPUT
    DS18B20_DQ_OUT(0); // Pull DQ low
    Delay_us(750);    // Hold low for 750 us
    DS18B20_DQ_OUT(1); //DQ=1
    Delay_us(15);     //15US
}
// Wait for DS18B20 response
// Return 1: DS18B20 not detected
// Return 0: present
uint8_t DS18B20_Check(void)
{
    uint8_t retry = 0;
    DS18B20_IO_IN();//SET PA0 INPUT
    while (DS18B20_DQ_IN() && retry < 200) {
        retry++;
        Delay_us(1);
    };
    if (retry >= 200)return 1;
    else retry = 0;
    while (!DS18B20_DQ_IN() && retry < 240) {
        retry++;
        Delay_us(1);
    };
    if (retry >= 240)return 1;
    return 0;
}
// Read one bit from DS18B20
// Return value: 1 or 0
uint8_t DS18B20_Read_Bit(void)                                    // read one bit
{
    uint8_t data;
    DS18B20_IO_OUT();//SET PA0 OUTPUT
    DS18B20_DQ_OUT(0);
    Delay_us(2);
    DS18B20_DQ_OUT(1);
    DS18B20_IO_IN();//SET PA0 INPUT
    Delay_us(12);
    if (DS18B20_DQ_IN())data = 1;
    else data = 0;
    Delay_us(50);
    return data;
}
// Read one byte from DS18B20
// Return value: received data
uint8_t DS18B20_Read_Byte(void)    // read one byte
{
    uint8_t i, j, dat;
    dat = 0;
    for (i = 1; i <= 8; i++) {
        j = DS18B20_Read_Bit();
        dat = (j << 7) | (dat >> 1);
    }
    return dat;
}
// Write one byte to DS18B20
// dat: byte to write
void DS18B20_Write_Byte(uint8_t dat)
{
    uint8_t j;
    uint8_t testb;
    DS18B20_IO_OUT();//SET PA0 OUTPUT;
    for (j = 1; j <= 8; j++) {
        testb = dat & 0x01;
        dat = dat >> 1;
        if (testb) {
            DS18B20_DQ_OUT(0); // Write 1
            Delay_us(2);
            DS18B20_DQ_OUT(1);
            Delay_us(60);
        } else {
            DS18B20_DQ_OUT(0); // Write 0
            Delay_us(60);
            DS18B20_DQ_OUT(1);
            Delay_us(2);
        }
    }
}
// Start temperature conversion
void DS18B20_Start(void)// ds1820 start convert
{
    DS18B20_Rst();
    DS18B20_Check();
    DS18B20_Write_Byte(0xcc);// skip rom
    DS18B20_Write_Byte(0x44);// convert
}
// Initialize the DS18B20 DQ pin and detect whether the sensor is present
// Return 1: not present
// Return 0: present
uint8_t DS18B20_Init(void)
{
    RCC_GPIOClockCmd(DS18B20_PORT, ENABLE);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Pin = DS18B20_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);
    GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);
    DS18B20_Rst();
    return DS18B20_Check();
}
// Read temperature from DS18B20
// Resolution: 0.1 C
// Return value: temperature (-550 to 1250)
short DS18B20_Get_Temp(void)
{
    uint8_t temp;
    uint8_t TL, TH;
    short tem;
    DS18B20_Start();                    // ds1820 start convert
    DS18B20_Rst();
    DS18B20_Check();
    DS18B20_Write_Byte(0xcc);// skip rom
    DS18B20_Write_Byte(0xbe);// convert
    TL = DS18B20_Read_Byte(); // LSB
    TH = DS18B20_Read_Byte(); // MSB

    if (TH > 7) {
        TH = ~TH;
        TL = ~TL;
        temp = 0; // Temperature is negative
    } else temp = 1; // Temperature is positive
    tem = TH; // Read high byte
    tem <<= 8;
    tem += TL; // Read low byte
    tem = (int)tem * 625 / 1000; // Convert
    if (temp)return tem; // Return the temperature value
    else return -tem;
}
