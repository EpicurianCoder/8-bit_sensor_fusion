/*
CS-463 Mini Project Main Arduino .ino code, using .h and .cpp files
 */

#include "i2c_baremetal.h" // Custom TWI driver
#include "fixed_point.h"   // Fixed-point math + trig lookups
#include "sensor_fusion.h" // Simple Filter
#include "projection.h"    // 3D to 2D
#include "transmission.h"  // Serial

void setup()
{
    I2C_Init();
    Setup_Sensors();
    Init_Filter();
    Serial.begin(115200); // High baud rate for streaming
}

void loop()
{
    // Read raw sensors, get Roll and Pitch, update points
    Orientation current_orientation = Update_Orientation();

    // Project the 3D to 2D
    Project_Plane(current_orientation);

    // Convert to bytes and send over Serial
    Transmit_Frame();

    // Add a delay to lock the framerate (around 50fps)
    delay(20);
}