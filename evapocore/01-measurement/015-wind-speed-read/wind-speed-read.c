/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  wind-speed-read.c
 * @brief Recording instant wind speed values ​​into `WindSpeedSample` struct.
 */

#include <stddef.h>
#include <stdint.h>

#include "wind-speed-read.h"
#include "../../02-providers/023-time/time-provider.h"
#include "../../02-providers/022-configurations/deployment-config.h"

/* Host mock based on FAO-56 Example 14. */
#define WIND_SPEED_MOCK_MS     (3.2)
#define WIND_SPEED_FALLBACK_MS (2.4)

Status WindSpeed_ReadInstant(WindSpeedSample *wind_sample) {
    if (wind_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    uint32_t timestamp = 0U;
    const Status time_status = TimeProvider_ReadTimestamp(&timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    wind_sample->speed_m_s       = WIND_SPEED_MOCK_MS;
    wind_sample->height_m        = CONFIG_WIND_HEIGHT_WMO_M;
    wind_sample->timestamp_utc_s = timestamp;
    wind_sample->source          = VALUE_SOURCE_SIMULATED;

    return STATUS_OK;
}

Status WindSpeed_ReadFallback(WindSpeedSample *wind_sample) {
    if (wind_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    uint32_t timestamp = 0U;
    const Status time_status = TimeProvider_ReadTimestamp(&timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    wind_sample->speed_m_s       = WIND_SPEED_FALLBACK_MS;
    wind_sample->height_m        = CONFIG_WIND_HEIGHT_FAO_M;
    wind_sample->timestamp_utc_s = timestamp;
    wind_sample->source          = VALUE_SOURCE_ESTIMATED;

    return STATUS_OK;
}
