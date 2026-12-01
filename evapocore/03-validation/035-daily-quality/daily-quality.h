/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  daily-quality.h
 * @brief Definitions for completeness of accumulated daily sets and string conversion.
 */

#ifndef DAILY_QUALITY_H
#define DAILY_QUALITY_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Quality statuses indicating the completeness of daily data. */
typedef enum {
    DAILY_QUALITY_COMPLETE = 0,   /**< Full dataset is available. */
    DAILY_QUALITY_DEGRADED,       /**< Partial data is missing, but usable. */
    DAILY_QUALITY_INSUFFICIENT    /**< Too much data is missing for reliable operations. */
} DailyQuality;

/**
 * @brief Returns the `DailyQuality` value as a string.
 *
 * @param[in] daily_quality A `DailyQuality` value. Values not matching any
 *                          defined enumerator are returned as "UNKNOWN DAILY QUALITY".
 *
 * @return "DAILY QUALITY COMPLETE", "DAILY QUALITY DEGRADED",
 *         "DAILY QUALITY INSUFFICIENT", or "UNKNOWN DAILY QUALITY" for unrecognized values.
 */
const char *DailyQuality_ToString(DailyQuality daily_quality);

#ifdef __cplusplus
}
#endif

#endif /* DAILY_QUALITY_H */
