/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  atm-pressure-read.c
 * @brief Recording instant atmospheric pressure values ​​into `PressureSample` struct.
 */

#include <stdint.h>
#include <stddef.h>

#include "atm-pressure-read.h"
#include "../../02-providers/023-time/time-provider.h"

/* Simulated atmospheric pressure: 101300 Pa (101.3 kPa). */
#define PRESSURE_SENSOR_MOCK_INSTANT  ((uint32_t)101300)

Status Pressure_ReadInstant(PressureSample *pressure_sample) {
    if (pressure_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    uint32_t timestamp = 0U;
    const Status time_status = TimeProvider_ReadTimestamp(&timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    pressure_sample->pressure_pa     = PRESSURE_SENSOR_MOCK_INSTANT;
    pressure_sample->timestamp_utc_s = timestamp;
    pressure_sample->source          = VALUE_SOURCE_SIMULATED;

    return STATUS_OK;
}
