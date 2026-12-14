/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  atm-pressure-read.c
 * @brief Validates provider-supplied atmospheric-pressure samples.
 */

#include <stddef.h>

#include "atm-pressure-read.h"
#include "03-validation/032-validation/validation.h"

Status Pressure_ValidateSample(PressureSample *pressure_sample) {

    if (pressure_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (pressure_sample->status != STATUS_OK) {
        return pressure_sample->status;
    }

    if (pressure_sample->source == VALUE_SOURCE_UNAVAILABLE) {
        pressure_sample->status  = STATUS_INVALID_VALUE;
        return pressure_sample->status;
    }

    if (!ValidPressurePa(pressure_sample->pressure_pa)) {
        pressure_sample->status  = STATUS_INVALID_VALUE;
        return pressure_sample->status;
    }

    return STATUS_OK;
}
