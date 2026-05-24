#ifndef FIXED_POINT_H
#define FIXED_POINT_H

#include <stdint.h>

// Fixed point math using Q8.8 Format
typedef int16_t fixed_t; // 16-bit Q8.8 fixed-point type

#define FIXED_SHIFT 8   // 8 bits for the fractional part
#define FIXED_SCALE 256 // 2^8

// Macros convert (integers <-> Q8.8 format)
#define INT_TO_FIXED(x) ((x) << FIXED_SHIFT)
#define FIXED_TO_INT(x) ((x) >> FIXED_SHIFT)

// Fixed-Point Multiplication
// Casts to 32-bit before multiplying to prevent integer overflow, then shifts back
#define FIXED_MULT(a, b) ((fixed_t)(((int32_t)(a) * (int32_t)(b)) >> FIXED_SHIFT))

// Trig functions using lookup tables
fixed_t fast_sin(int16_t angle);
fixed_t fast_cos(int16_t angle);

#endif // FIXED_POINT_H