/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  status.h
 * @brief Operation execution status definitions and string conversion.
 */

#ifndef EVAPOCORE_STATUS_H
#define EVAPOCORE_STATUS_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Status codes returned by operations. */
typedef enum {
    STATUS_OK = 0,          /**< Operation completed successfully. */
    STATUS_NULL_POINTER,    /**< Required pointer argument is NULL. */
    STATUS_INVALID_VALUE,   /**< Parameter value is out of range or invalid. */
    STATUS_UNAVAILABLE,     /**< Resource or service is currently unavailable. */
    STATUS_INTERNAL_ERROR   /**< Unexpected internal failure occurred. */
} Status;

/**
 * @brief Returns the `Status` as a string.
 *
 * @param[in] status A `Status` value. Values not matching any defined
 *                   enumerator are returned as "UNKNOWN STATUS".
 *
 * @return "STATUS OK", "STATUS NULL POINTER", "STATUS INVALID VALUE",
 *         "STATUS UNAVAILABLE", "STATUS INTERNAL ERROR", or
 *         "UNKNOWN STATUS" for unrecognized values.
 */
const char *Status_ToString(Status status);

#ifdef __cplusplus
}
#endif

#endif /* EVAPOCORE_STATUS_H */
