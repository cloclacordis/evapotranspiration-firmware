/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  validation.h
 * @brief Declarations for physical-range and domain-value validation.
 */

#ifndef VALIDATION_H
#define VALIDATION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Checks whether a value is within the accepted
 *        air-temperature range.
 *
 * @param[in] value Candidate temperature in C.
 *
 * @return true iff isfinite(value) && -100.0 <= value <= 100.0.
 *
 * @note The range is a temporary protective corridor, not a
 *       climate-derived bound.
 */
bool ValidTemperatureC(double value);

/**
 * @brief Checks air temperature in 0.01 degC without
 *        floating-point conversion.
 */
bool ValidTemperatureCentiC(int32_t value_centi_c);

/**
 * @brief Checks whether a value is a valid relative humidity.
 *
 * @param[in] value Candidate relative humidity in %.
 *
 * @return true iff isfinite(value) && 0.0 <= value <= 100.0.
 */
bool ValidHumidityPercent(double value);

/** @brief Checks relative humidity in 0.01 percent RH. */
bool ValidHumidityCentiPct(uint16_t value_centi_pct);

/**
 * @brief Checks whether pressure is within the corridor.
 *
 * @param value_pa Candidate pressure in Pa.
 *
 * @return true iff 30000 <= value <= 120000 Pa.
 *
 * @note This is an application plausibility bound only.
 */
bool ValidPressurePa(uint32_t value_pa);

/**
 * @brief Checks whether a value is a valid latitude, in radians.
 *
 * @param[in] phi Candidate latitude in rad.
 *
 * @return true iff `isfinite(phi) && -pi/2 <= phi <= +pi/2`.
 *         The full range, including the poles,
 *         is intentionally accepted.
 */
bool ValidLatitudeRad(double phi);

/**
 * @brief Checks whether a value is a valid day-of-year value.
 *
 * @param[in] J Candidate day of year.
 *
 * @return true iff 1 <= J <= 366. 366 is always accepted.
 *         Whether the year associated with J is a leap year
 *         is outside the scope of this function.
 */
bool ValidDayOfYear(uint16_t J);

#ifdef __cplusplus
}
#endif

#endif /* VALIDATION_H */
