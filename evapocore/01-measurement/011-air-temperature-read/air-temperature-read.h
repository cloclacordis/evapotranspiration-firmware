/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-temperature-read.h
 * @brief Instant air temperature measurement interface.
 */

#ifndef AIR_TEMPERATURE_READ_H
#define AIR_TEMPERATURE_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "../../03-validation/033-status/status.h"
#include "../../03-validation/031-value-source/value-source.h"

/** @brief Stores an instant air temperature sample (0.01 degC). */
typedef struct {
    int32_t     temperature_centi_c;  /**< Air temperature in 0.01 degC. */
    uint32_t    timestamp_utc_s;      /**< Sample acquisition UTC timestamp in seconds. */
    ValueSource source;               /**< Origin or source of the temperature value. */
} TemperatureSample;

/**
 * @brief Reads an instantaneous air temperature value from the sensor adapter.
 * @param[out] temperature_sample Pointer to the structure that stores an air temperature sample.
 *                                Must not be NULL.
 */
Status Temperature_ReadInstant(TemperatureSample *temperature_sample);

#ifdef __cplusplus
}
#endif

#endif /* AIR_TEMPERATURE_READ_H */
