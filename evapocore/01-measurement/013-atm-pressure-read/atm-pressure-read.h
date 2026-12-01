/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  atm-pressure-read.h
 * @brief Instant atmospheric pressure measurement interface.
 */

#ifndef ATM_PRESSURE_READ_H
#define ATM_PRESSURE_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "../../03-validation/033-status/status.h"
#include "../../03-validation/031-value-source/value-source.h"

/** @brief Stores an instant atmospheric pressure sample (Pa). */
typedef struct {
    uint32_t    pressure_pa;      /**< Atmospheric pressure in Pa. */
    uint32_t    timestamp_utc_s;  /**< Sample acquisition UTC timestamp in seconds. */
    ValueSource source;           /**< Origin or source of the pressure value. */
} PressureSample;

/**
 * @brief Reads an instantaneous atmospheric pressure value from the sensor adapter.
 * @param[out] pressure_sample Pointer to the structure that stores an atmospheric pressure sample.
 *                             Must not be NULL.
 */
Status Pressure_ReadInstant(PressureSample *pressure_sample);

#ifdef __cplusplus
}
#endif

#endif /* ATM_PRESSURE_READ_H */
