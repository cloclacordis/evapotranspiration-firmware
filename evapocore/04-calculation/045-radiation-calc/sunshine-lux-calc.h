/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file sunshine-lux-calc.h */

#ifndef SUNSHINE_LUX_CALC_H
#define SUNSHINE_LUX_CALC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

#include "../../03-validation/033-status/status.h"
#include "../../03-validation/031-value-source/value-source.h"

/** @brief Fixed-period sunshine-duration accumulator. */
typedef struct {
    double      threshold_lux;           /**< Bright-sample threshold in lx. */
    uint32_t    sample_period_sec;       /**< Nominal sample interval in sec. */
    uint32_t    bright_samples;          /**< Samples at or above threshold. */
    uint32_t    total_samples;           /**< Accepted samples. */
    double      n_hours;                 /**< Finalized sunshine duration in h. */
    bool        has_simulated_samples;   /**< At least one simulated sample. */
    bool        initialized;             /**< Initialized by `SunshineLux_Init()`. */
    bool        finalized;               /**< Finalized for the current day. */
    ValueSource source;                  /**< Provenance of the daily result. */
} SunshineLuxData;

/** @brief Initializes the accumulator and its sampling parameters. */
Status SunshineLux_Init(SunshineLuxData *data, double threshold_lux,
    uint32_t sample_period_sec);

/**
 * @brief Adds one sample to the current day's accumulator.
 *
 * Each accepted sample represents one configured sampling interval.
 * The caller must maintain that cadence; timestamps are not evaluated here.
 */
Status SunshineLux_Update(SunshineLuxData *data, double lux, ValueSource source);

/** @brief Converts accepted bright samples to sunshine duration (h). */
Status SunshineLux_FinalizeDay(SunshineLuxData *data);

/** @brief Clears daily counters while preserving configuration. */
Status SunshineLux_ResetDay(SunshineLuxData *data);

#ifdef __cplusplus
}
#endif

#endif /* SUNSHINE_LUX_CALC_H */
