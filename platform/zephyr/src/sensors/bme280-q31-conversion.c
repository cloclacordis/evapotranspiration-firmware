/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file bme280-q31-conversion.c */

#include <stddef.h>
#include "bme280-q31-conversion.h"

Status BME280_Q31ConvertToScaledInteger(int32_t q31_value,
    int8_t shift, int32_t scale, int64_t *out_value) {

    if (out_value == NULL) {
        return STATUS_NULL_POINTER;
    }

    if ((shift < 0) || (shift >= 31) || (scale <= 0)) {
        return STATUS_INVALID_VALUE;
    }

    const int32_t fractional_bits = 31 - (int32_t)shift;
    const int64_t denominator = INT64_C(1) << fractional_bits;
    const int64_t numerator = (int64_t)q31_value * (int64_t)scale;
    const int64_t half_denominator = denominator / INT64_C(2);

    int64_t converted;

    if (numerator >= 0) {
        converted =
            (numerator + half_denominator) / denominator;

    } else {
        converted =
            -(((-numerator) + half_denominator) / denominator);
    }

    *out_value = converted;
    return STATUS_OK;
}
