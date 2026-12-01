/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file daily-cycle.c */

#include <stddef.h>
#include <string.h>

#include "daily-cycle-internal.h"

Status RunDailyCycle(DailyResults *results, const char **failed_step) {
    if (failed_step == NULL) {
        return STATUS_NULL_POINTER;
    }

    *failed_step = "RunDailyCycle";

    if (results == NULL) {
        return STATUS_NULL_POINTER;
    }

    (void)memset(results, 0, sizeof(*results));

    results->t_sample.source = VALUE_SOURCE_UNAVAILABLE;
    results->humidity_sample.source = VALUE_SOURCE_UNAVAILABLE;
    results->pressure_sample.source = VALUE_SOURCE_UNAVAILABLE;
    results->pressure_source = VALUE_SOURCE_UNAVAILABLE;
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
