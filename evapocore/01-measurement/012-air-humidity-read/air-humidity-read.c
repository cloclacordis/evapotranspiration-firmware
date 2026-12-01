/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-humidity-read.c
 * @brief Recording instant relative humidity values ​​into `HumiditySample` struct.
 */

#include <stdint.h>
#include <stddef.h>

#include "air-humidity-read.h"
#include "../../02-providers/023-time/time-provider.h"

/* Simulated relative humidity: 70.00 %RH (in 0.01 %RH). */
#define HUMIDITY_SENSOR_MOCK_INSTANT   ((uint16_t)7000)

Status Humidity_ReadInstant(HumiditySample *humidity_sample) {
    if (humidity_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    uint32_t timestamp = 0U;
    const Status time_status = TimeProvider_ReadTimestamp(&timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    humidity_sample->relative_humidity_centi_pct = HUMIDITY_SENSOR_MOCK_INSTANT;
    humidity_sample->timestamp_utc_s             = timestamp;
    humidity_sample->source                      = VALUE_SOURCE_SIMULATED;

    return STATUS_OK;
}
