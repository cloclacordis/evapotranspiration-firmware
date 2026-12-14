/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-temperature-read.h
 * @brief Temperature sample type and channel-specific validation contract.
 */

#ifndef AIR_TEMPERATURE_READ_H
#define AIR_TEMPERATURE_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "02-providers/023-time/time-provider.h"

#include "03-validation/033-status/status.h"
#include "03-validation/031-value-source/value-source.h"

/** @brief Stores an instant air temperature sample (0.01 degC). */
typedef struct {
    int32_t              temperature_centi_c;  /**< Air temperature in 0.01 degC. */
    MeasurementTimestamp timestamp;            /**< Acquisition time UTC in seconds. */
    ValueSource          source;               /**< Origin of the temperature value. */
    Status               status;               /**< Acquisition and validation result. */
} TemperatureSample;

/**
 * @brief Validates the value already stored in a temperature sample.
 *
 * The function does not acquire data. It preserves the timestamp and provenance,
 * and validate/changes status. Changes status to `STATUS_INVALID_VALUE` when
 * the measured temperature is outside the accepted application range.
 *
 * @param[in,out] temperature_sample Sample returned by the selected measurement provider.
 *                The sample is populated by the active measurement provider.
 *
 * @return The channel status, a validation/acquisition error.
 */
Status Temperature_ValidateSample(TemperatureSample *temperature_sample);

#ifdef __cplusplus
}
#endif

#endif /* AIR_TEMPERATURE_READ_H */
