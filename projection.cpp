#include "projection.h"
#include <avr/pgmspace.h>
#include <Arduino.h>

// Global array holds 2D points (4 corners)
Point2D projected_points[4];

// BASE 3D MODEL
// A flat 2D plane centered at (0,0,0).
// Stored as fixed_t (Q8.8 format). 60 * 256 = 15360
const fixed_t base_plane[4][3] PROGMEM = {
    {-15360, 0, -15360}, // Front Left Corner
    {15360, 0, -15360},  // Front Right Corner
    {15360, 0, 15360},   // Back Right Corner
    {-15360, 0, 15360}   // Back Left Corner
};

void Project_Plane(Orientation current_angle)
{
    // Fetch pre-calculated sine and cosine for Roll and Pitch
    int16_t roll_deg = FIXED_TO_INT(current_angle.roll);
    int16_t pitch_deg = FIXED_TO_INT(current_angle.pitch);

    fixed_t sin_r = fast_sin(roll_deg);
    fixed_t cos_r = fast_cos(roll_deg);
    fixed_t sin_p = fast_sin(pitch_deg);
    fixed_t cos_p = fast_cos(pitch_deg);

    // Loop through each of the vertices
    for (int i = 0; i < 4; i++)
    {
        // Fetch original vertex from Flash (explicit sign casting)
        int32_t x = (int16_t)pgm_read_word(&base_plane[i][0]);
        int32_t y = (int16_t)pgm_read_word(&base_plane[i][1]);
        int32_t z = (int16_t)pgm_read_word(&base_plane[i][2]);

        // Pitch Rotation (Around X-Axis)
        int32_t x_pitch = x;
        int32_t y_pitch = FIXED_MULT(y, cos_p) - FIXED_MULT(z, sin_p);
        int32_t z_pitch = FIXED_MULT(y, sin_p) + FIXED_MULT(z, cos_p);

        // Roll Rotation (Around Z-Axis)
        int32_t x_roll = FIXED_MULT(x_pitch, cos_r) - FIXED_MULT(y_pitch, sin_r);
        int32_t y_roll = FIXED_MULT(x_pitch, sin_r) + FIXED_MULT(y_pitch, cos_r);
        int32_t z_roll = z_pitch;

        int32_t x_final = x_roll;
        int32_t y_final = y_roll;
        int32_t z_final = z_roll;

        // Perspective Projection
        // Match z_depth to Q8.8 with 32-bit width
        int32_t z_depth_fixed = z_final + ((int32_t)CAMERA_DISTANCE << 8);
        if (z_depth_fixed <= 0)
            z_depth_fixed = 1;

        // Scale values safely with 32-bit integers
        int32_t x_scaled = (x_final * FOCAL_LENGTH);
        int32_t y_scaled = (y_final * FOCAL_LENGTH);

        // We need to preserve Q8.8 its ability to represent fractional values
        // So we divide by the unshifted z_depth
        fixed_t x_projected_fixed = (x_scaled << 8) / z_depth_fixed;
        fixed_t y_projected_fixed = (y_scaled << 8) / z_depth_fixed;

        // Convert back to standard integers
        // Add screen offsets
        projected_points[i].x = FIXED_TO_INT(x_projected_fixed) + SCREEN_CENTER_X;
        projected_points[i].y = FIXED_TO_INT(y_projected_fixed) + SCREEN_CENTER_Y;

        // Safety Features to prevent overflow and keep points on screen
        if (projected_points[i].x > 100)
            projected_points[i].x = 100;
        else if (projected_points[i].x < 0)
            projected_points[i].x = 0;

        if (projected_points[i].y > 100)
            projected_points[i].y = 100;
        else if (projected_points[i].y < 0)
            projected_points[i].y = 0;
    }
}