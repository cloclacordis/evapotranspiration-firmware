/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  daily-quality.c
 * @brief Completeness statuses conversion into strings.
 */

#include "daily-quality.h"

const char *DailyQuality_ToString(const DailyQuality daily_quality) {

    switch (daily_quality) {

        case DAILY_QUALITY_COMPLETE:
            return "DAILY QUALITY COMPLETE";

        case DAILY_QUALITY_DEGRADED:
            return "DAILY QUALITY DEGRADED";

        case DAILY_QUALITY_INSUFFICIENT:
            return "DAILY QUALITY INSUFFICIENT";

        default:
            return "UNKNOWN DAILY QUALITY";
    }
}
