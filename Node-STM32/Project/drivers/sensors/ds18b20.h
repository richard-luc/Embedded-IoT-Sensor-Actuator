#ifndef __DS18B20_H
#define __DS18B20_H
// DS18B20 driver functions
// ALIENTEK
//2010/6/17
#include <stdint.h>

uint8_t DS18B20_Init(void);// Initialize DS18B20
short DS18B20_Get_Temp(void);// Read temperature
void DS18B20_Start(void);// Start temperature conversion
void DS18B20_Write_Byte(uint8_t dat);// Write one byte
uint8_t DS18B20_Read_Byte(void);// Read one byte
uint8_t DS18B20_Read_Bit(void);// Read one bit
uint8_t DS18B20_Check(void);// Check whether DS18B20 is present
void DS18B20_Rst(void);// Reset DS18B20
#endif
