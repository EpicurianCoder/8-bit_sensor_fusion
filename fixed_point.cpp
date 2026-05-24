#include "fixed_point.h"
#include <avr/pgmspace.h> // Uses flash memory for data storage

// TRIG Lookup table
// sin values in Q8.8 format, angles 0 to 90 degrees

const fixed_t sin_table[91] PROGMEM = {
    0, 4, 9, 13, 18, 22, 27, 31, 36, 40, 44, 49, 53, 58, 62, 66, 71, 75, 79,
    83, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128, 132, 136, 139,
    143, 147, 150, 154, 158, 161, 165, 168, 171, 175, 178, 181, 184, 187,
    190, 193, 196, 199, 202, 204, 207, 210, 212, 215, 217, 219, 222, 224,
    226, 228, 230, 232, 234, 236, 237, 239, 241, 242, 244, 245, 246, 248,
    249, 250, 251, 252, 253, 254, 254, 255, 255, 256, 256, 256, 256, 256, 256};

// Fetch sine from Flash
fixed_t fast_sin(int16_t angle)
{
    // Normalize to [0-359]
    while (angle < 0)
        angle += 360;
    while (angle >= 360)
        angle -= 360;

    if (angle <= 90)
    {
        return pgm_read_word(&sin_table[angle]);
    }
    else if (angle <= 180)
    {
        return pgm_read_word(&sin_table[180 - angle]);
    }
    else if (angle <= 270)
    {
        return -pgm_read_word(&sin_table[angle - 180]);
    }
    else
    {
        return -pgm_read_word(&sin_table[360 - angle]);
    }
}

// Cosine = Sine shifted 90 degrees
fixed_t fast_cos(int16_t angle)
{
    return fast_sin(angle + 90);
}