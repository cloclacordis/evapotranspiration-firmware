/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  time-provider.h
 * @brief Platform-independent UTC and monotonic measurement-time contract.
 */

#ifndef TIME_PROVIDER_H
#define TIME_PROVIDER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#include "03-validation/033-status/status.h"

/*
 * The STM32F4 RTC calendar supports the application's 2001-2099 year range.
 *
 * The RTC year field is two digits. `RTC_ISR.INITS` is set only when
 * the year field is nonzero. Since year 00 represents 2000,
 * the supported application range begins in 2001.
 */
#define TIME_PROVIDER_MIN_EPOCH UINT32_C(978307200)   /**< 2001-01-01T00:00:00Z. */
#define TIME_PROVIDER_MAX_EPOCH UINT32_C(4102444799)  /**< 2099-12-31T23:59:59Z. */

/**
 * @brief Trust level of the UTC component in an acquisition timestamp.
 *
 * TRUSTED comes from `RTC_Service`. HOLDOVER is extrapolated from a trusted
 * UTC/monotonic sync captured during the same MCU boot. UNAVAILABLE
 * means that at best only monotonic ordering is known; in this case,
 * the observation must not be assigned to a calendar hour or day.
 */
typedef enum {
    MEASUREMENT_TIME_TRUSTED = 0,  /**< UTC read from the trusted RTC. */
    MEASUREMENT_TIME_HOLDOVER,     /**< UTC extrapolated from a trusted UTC/monotonic sync. */
    MEASUREMENT_TIME_UNAVAILABLE   /**< Monotonic time is valid; calendar UTC is unknown. */
} MeasurementTimeQuality;

/**
 * @brief Correlated monotonic and UTC timestamps for one observation.
 *
 * @p monotonic_ms is valid for every successful call.
 * @p utc_seconds  is valid only when quality is TRUSTED or HOLDOVER.
 */
typedef struct {
    uint64_t               monotonic_ms;  /**< Since the same MCU boot. */
    uint32_t               utc_sec;       /**< Meaningful unless quality is UNAVAILABLE. */
    MeasurementTimeQuality quality;       /**< Trust level of the UTC component. */
} MeasurementTimestamp;

/**
 * @brief Reads the current UTC instant as seconds since 1970-01-01T00:00:00Z.
 *
 * This is the shared time-source interface used by measurement and calendar providers.
 * Application code does not depend on RTC registers or the host's time-zone settings.
 *
 * @param[out] out_timestamp    Destination in sec; must not be NULL and is unchanged
 *                              when the operation fails.
 *
 * @retval STATUS_OK            A timestamp in the supported application range.
 * @retval STATUS_NULL_POINTER  @p out_timestamp was NULL.
 * @retval STATUS_UNAVAILABLE   The clock is unset, untrusted, or out of range.
 */
Status TimeProvider_ReadTimestamp(uint32_t *out_timestamp);

/**
 * @brief Reads monotonic time and available UTC estimate.
 *
 * Implementations must always provide @p monotonic_ms when the platform clock is
 * operational. UTC may be TRUSTED, HOLDOVER, or UNAVAILABLE. HOLDOVER is only
 * possible while the same MCU boot remains active and a trusted sync exists.
 *
 * @param[out] out_time Destination; must not be NULL.
 *
 * @retval STATUS_OK A monotonic timestamp was produced.
 * @retval STATUS_NULL_POINTER @p out_time was NULL.
 * @retval STATUS_INTERNAL_ERROR The monotonic clock returned an invalid value.
 */
Status TimeProvider_ReadMeasurementTimestamp(MeasurementTimestamp *out_time);

/**
 * @brief Extrapolates UTC from a trusted UTC/monotonic sync.
 *
 * This function is platform-independent and contains no clock access. It only
 * performs the elapsed-time arithmetic used during same-boot RTC holdover.
 *
 * @param[in] sync_utc_sec         Trusted UTC seconds at the sync.
 * @param[in] sync_monotonic_ms    Monotonic milliseconds at the sync.
 * @param[in] current_monotonic_ms Current monotonic milliseconds.
 *
 * @param[out] out_utc_sec Estimated UTC; unchanged on failure.
 *
 * @return STATUS_OK, STATUS_INVALID_VALUE, STATUS_UNAVAILABLE, or
 *         STATUS_NULL_POINTER.
 */
Status MeasurementTime_ExtrapolateUTC(uint32_t sync_utc_sec,
    uint64_t sync_monotonic_ms, uint64_t current_monotonic_ms,
    uint32_t *out_utc_sec);

#ifdef __cplusplus
}
#endif

#endif /* TIME_PROVIDER_H */
