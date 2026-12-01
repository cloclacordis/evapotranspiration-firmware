/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-humidity-read.h
 * @brief Instant relative air humidity measurement interface.
 */

#ifndef AIR_HUMIDITY_READ_H
#define AIR_HUMIDITY_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "../../03-validation/033-status/status.h"
#include "../../03-validation/031-value-source/value-source.h"

/** @brief Stores an instant relative air humidity sample (0.01 %RH). */
typedef struct {
    uint16_t    relative_humidity_centi_pct;  /**< Relative air humidity in 0.01 %. */
    uint32_t    timestamp_utc_s;              /**< Sample acquisition UTC timestamp in seconds. */
    ValueSource source;                       /**< Origin or source of the humidity value. */
} HumiditySample;

/**
 * @brief Reads an instantaneous relative humidity value from the sensor adapter.
 * @param[out] humidity_sample Pointer to the structure that stores a relative air humidity sample.
 *                             Must not be NULL.
 */
Status Humidity_ReadInstant(HumiditySample *humidity_sample);

#ifdef __cplusplus
}
#endif

#endif /* AIR_HUMIDITY_READ_H */
