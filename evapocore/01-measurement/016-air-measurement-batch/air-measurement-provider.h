/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-measurement-provider.h
 * @brief Platform boundary for acquiring one batch of air measurements.
 */

#ifndef AIR_MEASUREMENT_PROVIDER_H
#define AIR_MEASUREMENT_PROVIDER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "air-measurement-batch.h"
#include "03-validation/033-status/status.h"

/** @brief Initializes the provider selected by the current platform build. */
Status AirMeasurementProvider_Init(void);

/**
 * @brief Acquires temperature, humidity and pressure into caller-owned storage.
 *
 * The provider resets the batch before each attempt.
 *
 * Provider-wide failure:
 * - returns a non-`STATUS_OK` value;
 * - leaves every channel in the unavailable state.
 *
 * Channel-specific failures:
 * - return `STATUS_OK` from the provider;
 * - are reported through individual sample statuses.
 *
 * The call runs in thread context and may block while hardware is accessed.
 *
 * @param[out] batch Destination; must not be NULL.
 *
 * @return STATUS_OK when the acquisition request completed.
 *         Per-channel failures are reported in the corresponding sample status.
 *         Provider-wide failures are returned as a project `Status` value.
 */
Status AirMeasurementProvider_ReadBatch(AirMeasurementBatch *batch);

#ifdef __cplusplus
}
#endif

#endif /* AIR_MEASUREMENT_PROVIDER_H */
