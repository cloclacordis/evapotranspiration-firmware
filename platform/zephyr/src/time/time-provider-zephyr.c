/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  time-provider-zephyr.c
 * @brief Provides monotonic time and RTC-based UTC with same-boot holdover.
 */

#include <zephyr/kernel.h>

#include "02-providers/023-time/time-provider.h"
#include "rtc-service.h"

K_MUTEX_DEFINE(s_time_sync_lock);

static bool s_time_sync_valid;
static uint32_t s_time_sync_utc_sec;
static int64_t s_time_sync_monotonic_ms;

Status TimeProvider_ReadTimestamp(uint32_t *out_timestamp) {
    return RTC_ReadEpoch(out_timestamp);
}

Status TimeProvider_ReadMeasurementTimestamp(MeasurementTimestamp *out_time) {

    if (out_time == NULL) {
        return STATUS_NULL_POINTER;
    }

    /*
     * Serializes RTC/monotonic pair and sync update.
     * Keeps concurrent measurement callers from replacing a newer sync
     * with an older pair when acquisition and console activity overlap.
     */
    k_mutex_lock(&s_time_sync_lock, K_FOREVER);

    uint32_t rtc_epoch_sec = 0U;
    const Status rtc_status = RTC_ReadEpoch(&rtc_epoch_sec);

    /* Pairs the RTC read with a monotonic reading from the same boot. */
    const int64_t monotonic_ms = k_uptime_get();

    if (monotonic_ms < 0) {
        k_mutex_unlock(&s_time_sync_lock);
        return STATUS_INTERNAL_ERROR;
    }

    MeasurementTimestamp result = {
        .monotonic_ms = (uint64_t)monotonic_ms,
        .utc_sec = 0U,
        .quality = MEASUREMENT_TIME_UNAVAILABLE
    };

    if (rtc_status == STATUS_OK) {

        s_time_sync_valid = true;
        s_time_sync_utc_sec = rtc_epoch_sec;
        s_time_sync_monotonic_ms = monotonic_ms;

        result.utc_sec = rtc_epoch_sec;
        result.quality = MEASUREMENT_TIME_TRUSTED;

    } else if (s_time_sync_valid) {

        uint32_t estimated_utc_sec = 0U;

        const Status estimate_status =
            MeasurementTime_ExtrapolateUTC(
                s_time_sync_utc_sec,
                (uint64_t)s_time_sync_monotonic_ms,
                (uint64_t)monotonic_ms,
                &estimated_utc_sec);

        if (estimate_status == STATUS_OK) {

            result.utc_sec = estimated_utc_sec;
            result.quality = MEASUREMENT_TIME_HOLDOVER;

        } else {

            s_time_sync_valid = false;
        }

    } else {

        /* No sync survives an MCU reboot; never invents calendar time. */
        s_time_sync_valid = false;
    }

    k_mutex_unlock(&s_time_sync_lock);
    *out_time = result;

    return STATUS_OK;
}
