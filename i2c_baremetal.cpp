#include "i2c_baremetal.h"

void I2C_Init()
{
    TWSR = 0x00;        // Prescaler (None, so it uses a value of 1)
    TWBR = 72;          // SCL Frequency = 100kHz for 16MHz Clock
    TWCR = (1 << TWEN); // Enable TWI
}

// Start condition, device address and write bit
void I2C_Start()
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)))
        ;
}

// Repeated start condition, device address and read/write bit
void I2C_Stop()
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

// Send a byte of data
void I2C_Write(uint8_t data)
{
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)))
        ;
}

// Read a byte and send ACK
uint8_t I2C_Read_Ack()
{
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)))
        ;
    return TWDR;
}

// Read a byte and send NACK
uint8_t I2C_Read_Nack()
{
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)))
        ;
    return TWDR;
}

void Setup_Sensors()
{
    // Accelerometer, 100Hz, all axes enabled
    I2C_Start();
    I2C_Write((ACCEL_ADDR << 1) | TW_WRITE);
    I2C_Write(0x20); // CTRL_REG1_A
    I2C_Write(0x57); // binary 01010111
    I2C_Stop();

    // Gyroscope, Normal mode, 200Hz
    I2C_Start();
    I2C_Write((GYRO_ADDR << 1) | TW_WRITE);
    I2C_Write(0x20); // CTRL_REG1
    I2C_Write(0x0F); // binary 00001111
    I2C_Stop();
}