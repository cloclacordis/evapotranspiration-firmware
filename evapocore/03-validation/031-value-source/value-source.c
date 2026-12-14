/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  value-source.c
 * @brief Input source values conversion into strings.
 */

#include "value-source.h"

const char *ValueSource_ToString(const ValueSource value_source) {

    switch (value_source) {

        case VALUE_SOURCE_MEASURED:
            return "MEASURED VALUE SOURCE";

        case VALUE_SOURCE_MODELLED:
            return "MODELLED VALUE SOURCE";

        case VALUE_SOURCE_ESTIMATED:
            return "ESTIMATED VALUE SOURCE";

        case VALUE_SOURCE_SIMULATED:
            return "SIMULATED VALUE SOURCE";

        case VALUE_SOURCE_UNAVAILABLE:
            return "UNAVAILABLE VALUE SOURCE";

        default:
            return "UNKNOWN VALUE SOURCE";
    }
}
