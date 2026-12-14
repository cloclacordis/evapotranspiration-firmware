/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  status.c
 * @brief Statuses conversion into strings.
 */

#include "status.h"

const char *Status_ToString(const Status status) {

    switch (status) {

        case STATUS_OK:
            return "STATUS OK";

        case STATUS_NULL_POINTER:
            return "STATUS NULL POINTER";

        case STATUS_INVALID_VALUE:
            return "STATUS INVALID VALUE";

        case STATUS_UNAVAILABLE:
            return "STATUS UNAVAILABLE";

        case STATUS_INTERNAL_ERROR:
            return "STATUS INTERNAL ERROR";

        default:
            return "UNKNOWN STATUS";
    }
}
