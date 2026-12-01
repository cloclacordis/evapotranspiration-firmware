/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-temperature-read.c
 * @brief Recording instant air temperature values ​​into `TemperatureSample` struct.
 */

#include <stdint.h>
#include <stddef.h>

#include "air-temperature-read.h"
#include "../../02-providers/023-time/time-provider.h"

/* Simulated air temperature in 0.01 degC (20.00). */
#define TEMPERATURE_SENSOR_MOCK_INSTANT   ((int32_t)2000)

Status Temperature_ReadInstant(TemperatureSample *temperature_sample) {
    if (temperature_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    uint32_t timestamp = 0U;
    const Status time_status = TimeProvider_ReadTimestamp(&timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    temperature_sample->temperature_centi_c = TEMPERATURE_SENSOR_MOCK_INSTANT;
    temperature_sample->timestamp_utc_s     = timestamp;
    temperature_sample->source              = VALUE_SOURCE_SIMULATED;

    return STATUS_OK;
}
