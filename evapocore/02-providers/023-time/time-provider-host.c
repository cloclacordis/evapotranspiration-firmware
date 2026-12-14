/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  time-provider-host.c
 * @brief Implements wall-clock UTC and monotonic timestamps for host builds.
 */

#define _POSIX_C_SOURCE 200809L

#include <time.h>
#include <stddef.h>

#include "time-provider.h"

Status TimeProvider_ReadTimestamp(uint32_t *out_timestamp) {

    if (out_timestamp == NULL) {
        return STATUS_NULL_POINTER;
    }

    const time_t now = time(NULL);

    if (now == (time_t)-1) {
        return STATUS_UNAVAILABLE;
    }

    const uintmax_t timestamp = (uintmax_t)now;

    if ((timestamp < (uintmax_t)TIME_PROVIDER_MIN_EPOCH) ||
        (timestamp > (uintmax_t)TIME_PROVIDER_MAX_EPOCH)) {

        return STATUS_UNAVAILABLE;
    }

    *out_timestamp = (uint32_t)timestamp;
    return STATUS_OK;
}

Status TimeProvider_ReadMeasurementTimestamp(MeasurementTimestamp *out_time) {

    if (out_time == NULL) {
        return STATUS_NULL_POINTER;
    }

    struct timespec monotonic_now;

    if (clock_gettime(CLOCK_MONOTONIC, &monotonic_now) != 0) {
        return STATUS_INTERNAL_ERROR;
    }

    const time_t utc_now = time(NULL);

    if (utc_now == (time_t)-1) {

        const MeasurementTimestamp unavailable = {
            .monotonic_ms = ((uint64_t)monotonic_now.tv_sec  * UINT64_C(1000))
                          + ((uint64_t)monotonic_now.tv_nsec / UINT64_C(1000000)),
            .utc_sec = 0U,
            .quality = MEASUREMENT_TIME_UNAVAILABLE
        };

        *out_time = unavailable;
        return STATUS_OK;
    }

    const uintmax_t utc_epoch = (uintmax_t)utc_now;
    const uint64_t monotonic_ms = ((uint64_t)monotonic_now.tv_sec  * UINT64_C(1000))
                                + ((uint64_t)monotonic_now.tv_nsec / UINT64_C(1000000));

    MeasurementTimestamp result = {
        .monotonic_ms = monotonic_ms,
        .utc_sec = 0U,
        .quality = MEASUREMENT_TIME_UNAVAILABLE
    };

    if ((utc_epoch >= (uintmax_t)TIME_PROVIDER_MIN_EPOCH) &&
        (utc_epoch <= (uintmax_t)TIME_PROVIDER_MAX_EPOCH)) {

        result.utc_sec = (uint32_t)utc_epoch;
        result.quality = MEASUREMENT_TIME_TRUSTED;
    }

    *out_time = result;
    return STATUS_OK;
}
