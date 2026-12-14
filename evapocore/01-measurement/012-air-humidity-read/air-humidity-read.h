/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-humidity-read.h
 * @brief Relative-humidity sample type and channel-specific validation contract.
 */

#ifndef AIR_HUMIDITY_READ_H
#define AIR_HUMIDITY_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "02-providers/023-time/time-provider.h"

#include "03-validation/033-status/status.h"
#include "03-validation/031-value-source/value-source.h"

/** @brief Stores an instant relative air humidity sample (0.01 %RH). */
typedef struct {
    uint16_t             humidity_centi_pct;  /**< Relative air humidity in 0.01 %. */
    MeasurementTimestamp timestamp;           /**< Acquisition time UTC in seconds. */
    ValueSource          source;              /**< Origin of the humidity value. */
    Status               status;              /**< Acquisition and validation result. */
} HumiditySample;

/**
 * @brief Validates the value already stored in a humidity sample.
 *
 * The function does not acquire data. It preserves the timestamp and provenance,
 * and validate/changes status. Changes status to `STATUS_INVALID_VALUE` when
 * relative humidity is outside the physical range [0, 100] percent.
 *
 * @param[in,out] humidity_sample Sample returned by the selected measurement provider.
 *                The sample is populated by the active measurement provider.
 *
 * @return The channel status, a validation/acquisition error.
 */
Status Humidity_ValidateSample(HumiditySample *humidity_sample);

#ifdef __cplusplus
}
#endif

#endif /* AIR_HUMIDITY_READ_H */
