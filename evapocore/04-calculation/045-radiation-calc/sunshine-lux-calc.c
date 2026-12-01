/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file sunshine-lux-calc.c */

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "sunshine-lux-calc.h"

#define SECONDS_PER_DAY  (86400ULL)
#define SECONDS_PER_HOUR (3600.0)

static bool SunshineLux_IsBright(const SunshineLuxData *data, const double lux) {
    return lux >= data->threshold_lux;
}

Status SunshineLux_Init(SunshineLuxData *data, const double threshold_lux,
    const uint32_t sample_period_sec) {
    if (data == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!isfinite(threshold_lux)  || (threshold_lux <= 0.0) ||
        (sample_period_sec == 0U) || ((uint64_t)sample_period_sec > SECONDS_PER_DAY)) {
        return STATUS_INVALID_VALUE;
    }

    data->threshold_lux         = threshold_lux;
    data->sample_period_sec     = sample_period_sec;
    data->bright_samples        = 0U;
    data->total_samples         = 0U;
    data->n_hours               = 0.0;
    data->has_simulated_samples = false;
    data->initialized           = true;
    data->finalized             = false;
    data->source                = VALUE_SOURCE_UNAVAILABLE;

    return STATUS_OK;
}

Status SunshineLux_Update(SunshineLuxData *data, const double lux,
    const ValueSource source) {
    if (data == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!data->initialized || data->finalized || !isfinite(lux) || (lux < 0.0)    ||
        ((source != VALUE_SOURCE_MEASURED) && (source != VALUE_SOURCE_SIMULATED)) ||
        (data->total_samples == UINT32_MAX)) {
        return STATUS_INVALID_VALUE;
    }

    data->total_samples++;

    if (SunshineLux_IsBright(data, lux)) {
        data->bright_samples++;
    }

    if (source == VALUE_SOURCE_SIMULATED) {
        data->has_simulated_samples = true;
    }

    return STATUS_OK;
}

Status SunshineLux_FinalizeDay(SunshineLuxData *data) {
    if (data == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!data->initialized || data->finalized || (data->total_samples == 0U)) {
        return STATUS_INVALID_VALUE;
    }

    const uint64_t observed_period_sec  =
         (uint64_t)data->total_samples  * (uint64_t)data->sample_period_sec;

    const uint64_t bright_period_sec    =
         (uint64_t)data->bright_samples * (uint64_t)data->sample_period_sec;

    if ((observed_period_sec  > SECONDS_PER_DAY)   ||
        (bright_period_sec    > SECONDS_PER_DAY)   ||
        (data->bright_samples > data->total_samples)) {
        return STATUS_INVALID_VALUE;
    }

    const double n_hours = (double)bright_period_sec / SECONDS_PER_HOUR;

    if (!isfinite(n_hours) || (n_hours > 24.0)) {
        return STATUS_INVALID_VALUE;
    }

    data->n_hours = n_hours;

    data->source = data->has_simulated_samples ?
        VALUE_SOURCE_SIMULATED : VALUE_SOURCE_MEASURED;
        
    data->finalized = true;

    return STATUS_OK;
}

Status SunshineLux_ResetDay(SunshineLuxData *data) {
    if (data == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!data->initialized) {
        return STATUS_INVALID_VALUE;
    }

    data->bright_samples        = 0U;
    data->total_samples         = 0U;
    data->n_hours               = 0.0;
    data->has_simulated_samples = false;
    data->finalized             = false;
    data->source                = VALUE_SOURCE_UNAVAILABLE;

    return STATUS_OK;
}
