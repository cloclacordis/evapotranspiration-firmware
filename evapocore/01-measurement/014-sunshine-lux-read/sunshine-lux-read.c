/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  sunshine-lux-read.c
 * @brief Recording instant illuminance values ​​into `SunshineLuxSample` struct.
 */

#include <stddef.h>
#include <stdint.h>

#include "sunshine-lux-read.h"
#include "../../02-providers/023-time/time-provider.h"

/* Host mock representing bright-sky conditions in lx. */
#define SUNSHINE_MOCK_LUX (55000.0)

Status SunshineLux_ReadInstant(SunshineLuxSample *lux_sample) {
    if (lux_sample == NULL) {
        return STATUS_NULL_POINTER;
    }

    uint32_t timestamp = 0U;
    const Status time_status = TimeProvider_ReadTimestamp(&timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    lux_sample->lux             = SUNSHINE_MOCK_LUX;
    lux_sample->timestamp_utc_s = timestamp;
    lux_sample->source          = VALUE_SOURCE_SIMULATED;

    return STATUS_OK;
}
