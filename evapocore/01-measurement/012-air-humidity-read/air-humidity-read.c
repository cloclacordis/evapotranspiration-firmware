/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-humidity-read.c
 * @brief Validates provider-supplied relative-humidity samples.
 */

#include <stddef.h>

#include "air-humidity-read.h"
#include "03-validation/032-validation/validation.h"

Status Humidity_ValidateSample(HumiditySample *humidity_sample) {

    if (humidity_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (humidity_sample->status != STATUS_OK) {
        return humidity_sample->status;
    }

    if (humidity_sample->source == VALUE_SOURCE_UNAVAILABLE) {
        humidity_sample->status  = STATUS_INVALID_VALUE;
        return humidity_sample->status;
    }

    if (!ValidHumidityCentiPct(humidity_sample->humidity_centi_pct)) {
        humidity_sample->status  = STATUS_INVALID_VALUE;
        return humidity_sample->status;
    }

    return STATUS_OK;
}
