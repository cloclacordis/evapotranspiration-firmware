/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file bme280-q31-conversion.h */

#ifndef BME280_Q31_CONVERSION_H
#define BME280_Q31_CONVERSION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "03-validation/033-status/status.h"

/**
 * @brief Converts a signed Q31 value into a scaled integer.
 *
 * Physical value = q31_value / 2^(31 - shift).
 * Rounding: nearest integer, ties away from zero.
 *
 * @param[in]  q31_value Signed Q31 input.
 * @param[in]  shift Q31 fractional scale, range [0, 30].
 * @param[in]  scale Positive integer output multiplier.
 * @param[out] out_value Converted value; unchanged on failure.
 */
Status BME280_Q31ConvertToScaledInteger(int32_t q31_value,
    int8_t shift, int32_t scale, int64_t *out_value);

#ifdef __cplusplus
}
#endif

#endif /* BME280_Q31_CONVERSION_H */
