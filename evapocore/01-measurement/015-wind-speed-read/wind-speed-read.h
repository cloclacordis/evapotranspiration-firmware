/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  wind-speed-read.h
 * @brief Instant wind speed measurement interface.
 */

#ifndef WIND_SPEED_READ_H
#define WIND_SPEED_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "../../03-validation/033-status/status.h"
#include "../../03-validation/031-value-source/value-source.h"

/** @brief Instant wind speed and measurement height. */
typedef struct {
    double      speed_m_s;         /**< Wind speed in m/s. */
    double      height_m;          /**< Measurement height in m. */
    uint32_t    timestamp_utc_s;   /**< Sample acquisition UTC timestamp in seconds. */
    ValueSource source;            /**< Origin or source of the values. */
} WindSpeedSample;

/**
 * @brief Reads the current wind-speed sample.
 * @param[out] wind_sample Destination. Must not be NULL.
 */
Status WindSpeed_ReadInstant(WindSpeedSample *wind_sample);

/**
 * @brief Supplies the configured wind-speed estimate when reading fails.
 *
 * The estimate is defined at the FAO-56 reference height of 2 m.
 * Its timestamp is the time at which the estimate is produced.
 *
 * @param[out] wind_sample Destination. Must not be NULL.
 */
Status WindSpeed_ReadFallback(WindSpeedSample *wind_sample);

#ifdef __cplusplus
}
#endif

#endif /* WIND_SPEED_READ_H */
