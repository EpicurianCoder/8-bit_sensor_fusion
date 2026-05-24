#ifndef SENSOR_FUSION_H
#define SENSOR_FUSION_H

#include <stdint.h>
#include "fixed_point.h"

// Struct for final 3D orientation
struct Orientation
{
    fixed_t roll;
    fixed_t pitch;
};

// Function Prototypes
void Init_Filter();
Orientation Update_Orientation();

#endif // SENSOR_FUSION_H