/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  time-provider.c
 * @brief Platform-independent UTC holdover arithmetic.
 */

#include <stddef.h>
#include "time-provider.h"

Status MeasurementTime_ExtrapolateUTC(const uint32_t sync_utc_sec,
    const uint64_t sync_monotonic_ms, const uint64_t current_monotonic_ms,
    uint32_t *out_utc_sec) {

        if (out_utc_sec == NULL) {
            return STATUS_NULL_POINTER;
        }

        if ((sync_utc_sec < TIME_PROVIDER_MIN_EPOCH) ||
            (sync_utc_sec > TIME_PROVIDER_MAX_EPOCH) ||
            (current_monotonic_ms < sync_monotonic_ms)) {

            return STATUS_INVALID_VALUE;
        }

        const uint64_t elapsed_ms =
            current_monotonic_ms - sync_monotonic_ms;

        const uint64_t elapsed_sec =
            elapsed_ms / UINT64_C(1000);

        const uint64_t estimated_utc =
            (uint64_t)sync_utc_sec + elapsed_sec;

        if ((estimated_utc < (uint64_t)TIME_PROVIDER_MIN_EPOCH) ||
            (estimated_utc > (uint64_t)TIME_PROVIDER_MAX_EPOCH)) {

            return STATUS_UNAVAILABLE;
        }

        *out_utc_sec = (uint32_t)estimated_utc;
        return STATUS_OK;
}
