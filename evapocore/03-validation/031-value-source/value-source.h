/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  value-source.h
 * @brief Input value source type definitions and string conversion.
 */

#ifndef VALUE_SOURCE_H
#define VALUE_SOURCE_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Value provenance categories. */
typedef enum {
    VALUE_SOURCE_MEASURED = 0,  /**< Physical measurement from the sensor. */
    VALUE_SOURCE_MODELLED,      /**< Reference value according to model (e.g., FAO-56). */
    VALUE_SOURCE_ESTIMATED,     /**< Value obtained using an estimation method. */
    VALUE_SOURCE_SIMULATED,     /**< Simulated data or mock value. */
    VALUE_SOURCE_UNAVAILABLE    /**< No valid value available. */
} ValueSource;

/**
 * @brief Returns the `ValueSource` value as a string.
 *
 * @param[in] value_source A `ValueSource` value. Values not matching any
 *                         defined enumerator are returned as "UNKNOWN VALUE SOURCE".
 *
 * @return "MEASURED VALUE SOURCE", "MODELLED VALUE SOURCE", "ESTIMATED VALUE SOURCE",
 *         "SIMULATED VALUE SOURCE", "UNAVAILABLE VALUE SOURCE", or
 *         "UNKNOWN VALUE SOURCE" for unrecognized values.
 */
const char *ValueSource_ToString(ValueSource value_source);

#ifdef __cplusplus
}
#endif

#endif /* VALUE_SOURCE_H */
