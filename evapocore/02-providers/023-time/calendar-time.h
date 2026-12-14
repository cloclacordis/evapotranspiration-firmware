/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file calendar-time.h */

#ifndef CALENDAR_TIME_H
#define CALENDAR_TIME_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "03-validation/033-status/status.h"

/* Fixed UTC offsets: minutes east of UTC. */
#define CALENDAR_TIME_MIN_UTC_OFFSET_MIN (-720)  /**< Min UTC offset in min (UTC-12:00). */
#define CALENDAR_TIME_MAX_UTC_OFFSET_MIN (840)   /**< Max UTC offset in min (UTC+14:00). */

/**
 * @brief A Gregorian calendar date and time.
 *
 * The caller defines whether it represents UTC or station standard time.
 */
typedef struct {
    uint16_t year;          /**< Year (e.g., 2026). */
    uint8_t  month;         /**< Month (1..12). */
    uint8_t  day;           /**< Day of month (1..31). */
    uint8_t  hour;          /**< Hour of day (0..23). */
    uint8_t  minute;        /**< Minute of hour (0..59). */
    uint8_t  second;        /**< Second of minute (0..59). */
} CalendarTime;


/**
 * @brief Convert a UTC calendar date/time to unsigned seconds since the Unix epoch.
 *
 * Supports 1970-01-01T00:00:00Z through 2106-02-07T06:28:15Z.
 * On failure, @p out_epoch is left unchanged.
 */
Status CalendarTime_ToEpoch(const CalendarTime *t, uint32_t *out_epoch);

/**
 * @brief Convert a Unix timestamp to a calendar date/time using a fixed UTC offset.
 *
 * Use @p utc_offset_min = 0 for UTC. Daylight-saving rules are not applied.
 * On failure, @p out_t is left unchanged.
 */
Status CalendarTime_FromEpoch(uint32_t epoch,
    int32_t utc_offset_min, CalendarTime *out_t);

#ifdef __cplusplus
}
#endif

#endif /* CALENDAR_TIME_H */
