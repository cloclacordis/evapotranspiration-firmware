/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  sunshine-lux-read.h
 * @brief Instant illuminance measurement interface.
 */

#ifndef SUNSHINE_LUX_READ_H
#define SUNSHINE_LUX_READ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "../../03-validation/033-status/status.h"
#include "../../03-validation/031-value-source/value-source.h"

/** @brief Instant illuminance sample. */
typedef struct {
    double      lux;              /**< Illuminance in lx. */
    uint32_t    timestamp_utc_s;  /**< Sample acquisition UTC timestamp in seconds. */
    ValueSource source;           /**< Origin or source of the illuminance value. */
} SunshineLuxSample;

/**
 * @brief Reads one illuminance sample.
 *
 * Illuminance is a photometric proxy;
 * it is not the FAO/WMO direct-beam irradiance input.
 *
 * @param[out] lux_sample Destination. Must not be NULL.
 */
Status SunshineLux_ReadInstant(SunshineLuxSample *lux_sample);

#ifdef __cplusplus
}
#endif

#endif /* SUNSHINE_LUX_READ_H */
