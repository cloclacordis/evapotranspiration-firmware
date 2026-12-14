/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-measurement-provider-host.c
 * @brief Deterministic simulated provider used by host builds and tests.
 */

#include <stddef.h>

#include "air-measurement-provider.h"

#include "02-providers/023-time/time-provider.h"
#include "03-validation/031-value-source/value-source.h"

#define HOST_TEMPERATURE_CENTI_C INT32_C(2000)
#define HOST_HUMIDITY_CENTI_PCT  UINT16_C(7000)
#define HOST_PRESSURE_PA         UINT32_C(101300)

Status AirMeasurementProvider_Init(void) {
    return STATUS_OK;
}

Status AirMeasurementProvider_ReadBatch(AirMeasurementBatch *batch) {

    if (batch == NULL) {
        return STATUS_NULL_POINTER;
    }

    AirMeasurementBatch_Reset(batch);
    MeasurementTimestamp measurement_timestamp;

    const Status time_status =
        TimeProvider_ReadMeasurementTimestamp(&measurement_timestamp);

    if (time_status != STATUS_OK) {
        return time_status;
    }

    /* The mock represents one observation of all three channels. */
    batch->temperature.temperature_centi_c = HOST_TEMPERATURE_CENTI_C;
    batch->temperature.timestamp = measurement_timestamp;
    batch->temperature.source = VALUE_SOURCE_SIMULATED;
    batch->temperature.status = STATUS_OK;

    batch->humidity.humidity_centi_pct = HOST_HUMIDITY_CENTI_PCT;
    batch->humidity.timestamp = measurement_timestamp;
    batch->humidity.source = VALUE_SOURCE_SIMULATED;
    batch->humidity.status = STATUS_OK;

    batch->pressure.pressure_pa = HOST_PRESSURE_PA;
    batch->pressure.timestamp = measurement_timestamp;
    batch->pressure.source = VALUE_SOURCE_SIMULATED;
    batch->pressure.status = STATUS_OK;

    return STATUS_OK;
}
