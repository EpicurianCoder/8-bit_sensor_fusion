#ifndef PROJECTION_H
#define PROJECTION_H

#include <stdint.h>
#include "fixed_point.h"
#include "sensor_fusion.h"

// 3D Points (using Q8.8)
struct Point3D
{
    fixed_t x, y, z;
};

// 2D Points (Standard Integers for Screen)
struct Point2D
{
    int16_t x, y;
};

// Projection Constants for a theoretical 100x100 pixel screen
#define SCREEN_CENTER_X 50
#define SCREEN_CENTER_Y 50
#define FOCAL_LENGTH 80
#define CAMERA_DISTANCE 140 // Distance of camera from centre point

// Make the projected points accessible to main
extern Point2D projected_points[4];

// Function Prototypes
void Project_Plane(Orientation current_angle);

#endif // PROJECTION_H