/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  daily-cycle.c
 * @brief Executes one synchronous (diagnostic) acquisition/calculation cycle.
 */

#include <stddef.h>
#include <string.h>

#include "daily-cycle.h"
#include "daily-cycle-internal.h"

#include "01-measurement/016-air-measurement-batch/air-measurement-batch.h"

#include "03-validation/031-value-source/value-source.h"
#include "03-validation/033-status/status.h"

Status RunDailyCycle(DailyResults *results, const char **failed_step) {

    if (failed_step == NULL) {
        return STATUS_NULL_POINTER;
    }

    *failed_step = "RunDailyCycle";

    if (results == NULL) {
        return STATUS_NULL_POINTER;
    }

    (void)memset(results, 0, sizeof(*results));

    AirMeasurementBatch_Reset(&results->air_measurements);

    results->pressure_input_source = VALUE_SOURCE_UNAVAILABLE;
    
    results->wind_sample.source = VALUE_SOURCE_UNAVAILABLE;
    results->lux_sample.source = VALUE_SOURCE_UNAVAILABLE;
    results->sunshine_data.source = VALUE_SOURCE_UNAVAILABLE;
    results->trace.lux_failed_sample_index = UINT32_MAX;

    *failed_step = "OK";

    Status status = DailyCycle_Initialize(results, failed_step);

    if (status != STATUS_OK) {
        return status;
    }

    status = DailyCycle_Acquire(results, failed_step);

    if (status != STATUS_OK) {
        return status;
    }

    status = DailyCycle_Calculate(results, failed_step);
    
    if (status != STATUS_OK) {
        return status;
    }

    return STATUS_OK;
}
