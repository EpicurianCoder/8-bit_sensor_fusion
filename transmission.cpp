#include "transmission.h"
#include <Arduino.h> // Serial

void Transmit_Frame()
{
    // Sending unique Sync byte marking frame start
    Serial.write(SYNC_BYTE);

    // Transmit 4 corner points safely
    for (int i = 0; i < 4; i++)
    {
        // Cast 16-bit to 8-bit signed integer
        int8_t safe_x = (int8_t)projected_points[i].x;
        int8_t safe_y = (int8_t)projected_points[i].y;

        // Safety Mechanism
        // If X matches the sync byte value (-1 or 255), move it safely away
        if (safe_x == -1 || (uint8_t)safe_x == 0xFF)
        {
            safe_x = -2;
        }

        // If Y matches the sync byte value (-1 or 255), move it safely away
        if (safe_y == -1 || (uint8_t)safe_y == 0xFF)
        {
            safe_y = -2;
        }

        // Send the clean (and safe) data
        Serial.write(safe_x);
        Serial.write(safe_y);
    }
}