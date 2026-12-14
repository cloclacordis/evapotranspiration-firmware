/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  atm-pressure-read.h
 * @brief Atmospheric-pressure sample type and channel-specific validation contract.
 */

#ifndef ATM_PRESSURE_READ_H
#define ATM_PRESSURE_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "02-providers/023-time/time-provider.h"

#include "03-validation/033-status/status.h"
#include "03-validation/031-value-source/value-source.h"

/** @brief Stores an instant atmospheric pressure sample (Pa). */
typedef struct {
    uint32_t             pressure_pa;      /**< Atmospheric pressure in Pa. */
    MeasurementTimestamp timestamp;        /**< Acquisition time UTC in seconds. */
    ValueSource          source;           /**< Origin of the pressure value. */
    Status               status;           /**< Acquisition and validation result. */
} PressureSample;

/**
 * @brief Validates the value already stored in a pressure sample.
 *
 * The function does not acquire data. It preserves the timestamp and provenance,
 * and validate/changes status. Changes status to `STATUS_INVALID_VALUE` when
 * the measured pressure is outside the accepted terrestrial range.
 *
 * @param[in,out] pressure_sample Sample returned by the selected measurement provider.
 *                The sample is populated by the active measurement provider.
 *
 * @return The channel status, a validation/acquisition error.
 */
Status Pressure_ValidateSample(PressureSample *pressure_sample);

#ifdef __cplusplus
}
#endif

#endif /* ATM_PRESSURE_READ_H */
