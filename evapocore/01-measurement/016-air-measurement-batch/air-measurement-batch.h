/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-measurement-batch.h
 * @brief Groups the existing temperature, humidity and pressure sample types.
 */

#ifndef AIR_MEASUREMENT_BATCH_H
#define AIR_MEASUREMENT_BATCH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "01-measurement/013-atm-pressure-read/atm-pressure-read.h"
#include "01-measurement/012-air-humidity-read/air-humidity-read.h"
#include "01-measurement/011-air-temperature-read/air-temperature-read.h"

/**
 * @brief One provider response containing three air measurement channels.
 *        Each channel retains its own value, timestamp, provenance and status.
 */
typedef struct {
    TemperatureSample  temperature;  /**< Air temperature channel. */
    HumiditySample     humidity;     /**< Relative air humidity channel. */
    PressureSample     pressure;     /**< Atmospheric pressure channel. */
} AirMeasurementBatch;

/**
 * @brief Resets every channel to an explicit unavailable state.
 * @param[out] batch Destination; a NULL pointer is ignored.
 */
void AirMeasurementBatch_Reset(AirMeasurementBatch *batch);

#ifdef __cplusplus
}
#endif

#endif /* AIR_MEASUREMENT_BATCH_H */
