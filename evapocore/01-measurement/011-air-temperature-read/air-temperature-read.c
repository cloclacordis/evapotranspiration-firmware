/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-temperature-read.c
 * @brief Validates provider-supplied temperature samples.
 */

#include <stddef.h>

#include "air-temperature-read.h"
#include "03-validation/032-validation/validation.h"

Status Temperature_ValidateSample(TemperatureSample *temperature_sample) {
    
    if (temperature_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (temperature_sample->status != STATUS_OK) {
        return temperature_sample->status;
    }

    if (temperature_sample->source == VALUE_SOURCE_UNAVAILABLE) {
        temperature_sample->status  = STATUS_INVALID_VALUE;
        return temperature_sample->status;
    }

    if (!ValidTemperatureCentiC(temperature_sample->temperature_centi_c)) {
        temperature_sample->status  = STATUS_INVALID_VALUE;
        return temperature_sample->status;
    }

    return STATUS_OK;
}
