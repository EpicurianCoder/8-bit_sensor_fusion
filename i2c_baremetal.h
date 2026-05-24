#ifndef I2C_BAREMETAL_H
#define I2C_BAREMETAL_H

#include <avr/io.h>   // register access
#include <util/twi.h> // TWI status codes
#include <stdint.h>

// I2C Addresses
#define ACCEL_ADDR 0x19 // LSM303 Accelerometer
#define GYRO_ADDR 0x6B  // L3GD20H Gyroscope

// Function Prototypes
void I2C_Init();
void I2C_Start();
void I2C_Stop();
void I2C_Write(uint8_t data);
uint8_t I2C_Read_Ack();
uint8_t I2C_Read_Nack();
void Setup_Sensors();

#endif // I2C_BAREMETAL_H