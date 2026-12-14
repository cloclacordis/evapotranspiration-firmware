/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  air-measurement-batch.c
 * @brief Initializes a provider response without retaining stale observations.
 */

#include <string.h>

#include "air-measurement-batch.h"

#include "02-providers/023-time/time-provider.h"

#include "03-validation/031-value-source/value-source.h"
#include "03-validation/033-status/status.h"

void AirMeasurementBatch_Reset(AirMeasurementBatch *batch) {

    if (batch == NULL) {
        return;
    }

    (void)memset(batch, 0, sizeof(*batch));

    batch->temperature.status = STATUS_UNAVAILABLE;
    batch->temperature.source = VALUE_SOURCE_UNAVAILABLE;
    batch->temperature.timestamp.quality = MEASUREMENT_TIME_UNAVAILABLE;

    batch->humidity.status = STATUS_UNAVAILABLE;
    batch->humidity.source = VALUE_SOURCE_UNAVAILABLE;
    batch->humidity.timestamp.quality = MEASUREMENT_TIME_UNAVAILABLE;

    batch->pressure.status = STATUS_UNAVAILABLE;
    batch->pressure.source = VALUE_SOURCE_UNAVAILABLE;
    batch->pressure.timestamp.quality = MEASUREMENT_TIME_UNAVAILABLE;
}
