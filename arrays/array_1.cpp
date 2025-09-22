#include <iostream>
#include <array>
#include <cmath>

// Look up table - Memory optimization in ES
/**
 * Common in embedded systems for:
 * - Trigonometric values
 * - CRC Tables
 * - Sensor calibration curves
 * - Protocol encodings
 * 
 */
constexpr std::array<float, 360> sinTable = []
{
    std::array<float, 360> table {};
    for (int i = 0; i < 360; ++i)
    {
        table[i] = std::sin(i * 3.1415f / 180.0f);

    }
    return table;
}();

int main() {
    float s = sinTable[angleDegrees];
}