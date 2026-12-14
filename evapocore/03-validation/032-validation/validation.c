/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  validation.c
 * @brief Validate physical ranges and domain values.
 */

#include <math.h>

#include "validation.h"
#include "03-validation/034-math-utils/math-utils.h"

bool ValidTemperatureC(const double value) {
    return isfinite(value)
        && (value >= -100.0)
        && (value <=  100.0);
}

bool ValidTemperatureCentiC(const int32_t value_centi_c) {
    return (value_centi_c >= -INT32_C(10000))
        && (value_centi_c <=  INT32_C(10000));
}

bool ValidHumidityPercent(const double value) {
    return isfinite(value)
        && (value >= 0.0)
        && (value <= 100.0);
}

bool ValidHumidityCentiPct(const uint16_t value_centi_pct) {
    return value_centi_pct <= UINT16_C(10000);
}

bool ValidPressurePa(const uint32_t value_pa) {
    return (value_pa >= UINT32_C(30000))
        && (value_pa <= UINT32_C(120000));
}

bool ValidLatitudeRad(const double phi) {
    return isfinite(phi)
        && (phi >= -(PI / 2.0))
        && (phi <=  (PI / 2.0));
}

bool ValidDayOfYear(const uint16_t J) {
    return (J >= 1U) && (J <= 366U);
}
