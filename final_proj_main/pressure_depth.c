/*Converts gauge pressure in hPa to depth in meters.
 p=~1025.0f for seawater */
#include <stdio.h>

float hpa_to_depth_m(float pressure_hpa, float density_kg_m3, float calibration) {
    const float g = 9.80665f;                   // standard gravity (m/s^2)
    float pressure_pa = (pressure_hpa - calibration) * 100.0f;  // 1 hPa = 100 Pa
    return pressure_pa / (density_kg_m3 * g);
}
