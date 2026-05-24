#include "sensor_fusion.h"
#include "i2c_baremetal.h"

// Variables to hold the current angles in Q8.8 format
fixed_t current_roll = 0;
fixed_t current_pitch = 0;

// The constants for the filter are:
// 80% Gyro, 20% Accel
// Alpha = 0.80 (approx 205 in Q8.8 format)
// 1-Alpha = 0.20 (approx 51 in Q8.8 format)
const fixed_t ALPHA = 205;
const fixed_t ONE_MINUS_ALPHA = 51;

void Init_Filter()
{
    current_roll = 0;
    current_pitch = 0;
}

Orientation Update_Orientation()
{
    // Poll Accelerometer
    I2C_Start();
    I2C_Write((ACCEL_ADDR << 1) | TW_WRITE);
    I2C_Write(0x28 | 0x80); // 0x28 is OUT_X_L_A. 0x80 enables auto-increment

    I2C_Start();
    I2C_Write((ACCEL_ADDR << 1) | TW_READ);

    uint8_t ax_l = I2C_Read_Ack();
    uint8_t ax_h = I2C_Read_Ack();
    uint8_t ay_l = I2C_Read_Ack();
    uint8_t ay_h = I2C_Read_Ack();
    uint8_t az_l = I2C_Read_Ack();
    uint8_t az_h = I2C_Read_Nack();
    I2C_Stop();

    // Join bytes (High << 8 | Low)
    int16_t accel_x = (ax_h << 8) | ax_l;
    int16_t accel_y = (ay_h << 8) | ay_l;
    int16_t accel_z = (az_h << 8) | az_l;

    // Poll Gyroscope
    I2C_Start();
    I2C_Write((GYRO_ADDR << 1) | TW_WRITE);
    I2C_Write(0x28 | 0x80); // 0x28 is OUT_X_L. 0x80 enables auto-increment

    I2C_Start();
    I2C_Write((GYRO_ADDR << 1) | TW_READ);

    uint8_t gx_l = I2C_Read_Ack();
    uint8_t gx_h = I2C_Read_Ack();
    uint8_t gy_l = I2C_Read_Ack();
    uint8_t gy_h = I2C_Read_Ack();
    uint8_t gz_l = I2C_Read_Ack();
    uint8_t gz_h = I2C_Read_Nack();
    I2C_Stop();

    int16_t gyro_x = (gx_h << 8) | gx_l;
    int16_t gyro_y = (gy_h << 8) | gy_l;

    // Scaling for the Math

    // Accel Angles
    // Multiply by 360 and divide by 256 (>> 8)
    // maps 16384 to 90 degrees (Q8.8)
    fixed_t accel_roll = ((int32_t)accel_y * 360) >> 8;
    fixed_t accel_pitch = ((int32_t)-accel_x * 360) >> 8;

    // Gyro Angle Steps
    // Scalar for setting the sensitivity/stability
    const int32_t GYRO_SCALAR = 10; // INCREASE for more sensitivity, DECREASE for more stability.
    fixed_t gyro_roll_step = ((int32_t)gyro_x * GYRO_SCALAR) >> 8;
    fixed_t gyro_pitch_step = ((int32_t)gyro_y * GYRO_SCALAR) >> 8;

    // Simple Complementary Filter
    // new_angle = ALPHA * (current_angle + gyro_step) + (1-ALPHA) * accel_angle
    fixed_t combined_roll = current_roll + gyro_roll_step;
    current_roll = FIXED_MULT(ALPHA, combined_roll) + FIXED_MULT(ONE_MINUS_ALPHA, accel_roll);

    fixed_t combined_pitch = current_pitch + gyro_pitch_step;
    current_pitch = FIXED_MULT(ALPHA, combined_pitch) + FIXED_MULT(ONE_MINUS_ALPHA, accel_pitch);

    // Return the current orientation as a struct
    Orientation final_orientation;
    final_orientation.roll = current_roll;
    final_orientation.pitch = current_pitch;

    return final_orientation;
}