/*
 * pressure_depth.h
 * Converts gauge pressure in hPa to depth in meters.
 *
 * Author: David Carter, Gage Matt, Peter Webster
 * License: MIT (see LICENSE)
 */

float hpa_to_depth_m(float pressure_hpa, float density_kg_m3, float calibration);