/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  bme280-adapter.c
 * @brief Converts one BME280 Read/Decode result into EvapoCore samples.
 *
 * One `sensor_read()` obtains all channels. Decoding and validation remain
 * independent per channel; this file performs only driver-facing conversion.
 */

#include <errno.h>
#include <limits.h>

#include <stddef.h>
#include <stdbool.h>

#include <zephyr/kernel.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <zephyr/logging/log.h>

#include <zephyr/rtio/rtio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor_data_types.h>

#include "01-measurement/016-air-measurement-batch/air-measurement-batch.h"
#include "01-measurement/016-air-measurement-batch/air-measurement-provider.h"

#include "02-providers/023-time/time-provider.h"

#include "03-validation/031-value-source/value-source.h"
#include "03-validation/033-status/status.h"

#include "bme280-q31-conversion.h"

#define BME280_NODE DT_NODELABEL(bme280)
#define BME280_BUFFER_SIZE 128U

LOG_MODULE_REGISTER(bme280_adapter, LOG_LEVEL_INF);

#if !DT_NODE_EXISTS(BME280_NODE)
#error "Devicetree node label 'bme280' is required"
#endif

#if !DT_NODE_HAS_STATUS(BME280_NODE, okay)
#error "The BME280 Devicetree node must have status = \"okay\""
#endif

static const struct device *const s_bme280_dev =
    DEVICE_DT_GET(BME280_NODE);

SENSOR_DT_READ_IODEV(s_bme280_iodev, BME280_NODE,
    { SENSOR_CHAN_AMBIENT_TEMP, 0 },
    { SENSOR_CHAN_HUMIDITY, 0 },
    { SENSOR_CHAN_PRESS, 0 });

RTIO_DEFINE(s_bme280_rtio, 1, 1);
K_MUTEX_DEFINE(s_bme280_read_lock);

static const struct sensor_decoder_api *s_bme280_decoder;
static bool s_bme280_ready;

/** @brief Converts a negative Zephyr errno into the project's status. */
static Status MapDriverError(const int error) {

    if (error == -EINVAL) {
        return STATUS_INTERNAL_ERROR;
    }

    return STATUS_UNAVAILABLE;
}

/** @brief Decodes one frame for one scalar BME280 channel. */
static int DecodeChannel(const uint8_t *buffer, const enum sensor_channel channel,
    struct sensor_q31_data *out_data) {

    uint32_t fit = 0U;

    const struct sensor_chan_spec channel_spec = {
        .chan_type = (uint16_t)channel,
        .chan_idx = 0U
    };

    const int decoded =
        s_bme280_decoder->decode(buffer, channel_spec, &fit, 1U, out_data);

    if (decoded != 1) {
        return (decoded < 0) ? decoded : -ENODATA;
    }

    return (out_data->header.reading_count == 1U) ? 0 : -ENODATA;
}

Status AirMeasurementProvider_Init(void) {

    s_bme280_ready = false;
    s_bme280_decoder = NULL;

    if (!device_is_ready(s_bme280_dev)) {
        LOG_ERR("BME280 device is not ready; check driver initialization and I2C wiring");
        return STATUS_UNAVAILABLE;
    }

    const int ret =
        sensor_get_decoder(s_bme280_dev, &s_bme280_decoder);

    if ((ret != 0)
     || (s_bme280_decoder == NULL)
     || (s_bme280_decoder->decode == NULL)) {

        LOG_ERR("sensor_get_decoder failed: %d", ret);
        return (ret != 0) ? MapDriverError(ret) : STATUS_INTERNAL_ERROR;
    }

    s_bme280_ready = true;
    return STATUS_OK;
}

Status AirMeasurementProvider_ReadBatch(AirMeasurementBatch *batch) {

    if (batch == NULL) {
        return STATUS_NULL_POINTER;
    }

    AirMeasurementBatch_Reset(batch);

    if (!s_bme280_ready || !device_is_ready(s_bme280_dev)) {
        return STATUS_UNAVAILABLE;
    }

    /* `RTIO_DEFINE` provides one reusable context; serialize access to it. */
    const int lock_ret = k_mutex_lock(&s_bme280_read_lock, K_FOREVER);

    if (lock_ret != 0) {
        return STATUS_INTERNAL_ERROR;
    }

    /* The local buffer is word-aligned for the driver's encoded data. */
    union {
        uint32_t align;
        uint8_t bytes[BME280_BUFFER_SIZE];
    } encoded = {0};

    /* One request obtains all configured channels into the same encoded frame. */
    const int read_ret = sensor_read(&s_bme280_iodev, &s_bme280_rtio,
        encoded.bytes, sizeof(encoded.bytes));

    /* Timestamp completion of the acquisition attempt, including failed reads. */
    MeasurementTimestamp timestamp;
    Status result = TimeProvider_ReadMeasurementTimestamp(&timestamp);

    if (result != STATUS_OK) {
        LOG_ERR("Measurement timestamp unavailable: %d", result);
        goto unlock;
    }

    /* BME280 returns one coordinated sample, so all channel times are equal. */
    batch->temperature.timestamp = timestamp;
    batch->humidity.timestamp = timestamp;
    batch->pressure.timestamp = timestamp;

    if (read_ret != 0) {
        LOG_ERR("sensor_read failed: %d", read_ret);
        result = MapDriverError(read_ret);
        goto unlock;
    }

    struct sensor_q31_data temperature_data = {0};
    struct sensor_q31_data humidity_data = {0};
    struct sensor_q31_data pressure_data = {0};

    const int temp_ret =
        DecodeChannel(encoded.bytes, SENSOR_CHAN_AMBIENT_TEMP,
            &temperature_data);

    const int humidity_ret =
        DecodeChannel(encoded.bytes, SENSOR_CHAN_HUMIDITY,
            &humidity_data);

    const int pressure_ret =
        DecodeChannel(encoded.bytes, SENSOR_CHAN_PRESS,
            &pressure_data);

    /* Decode failures stay local: a bad channel must not discard valid peers. */
    if (temp_ret == 0) {

        int64_t scaled = 0;
        const Status conversion =
            BME280_Q31ConvertToScaledInteger(
                temperature_data.readings[0].temperature,
                temperature_data.shift, INT32_C(100), &scaled);

        batch->temperature.source = VALUE_SOURCE_MEASURED;

        if ((conversion == STATUS_OK)
         && (scaled >= INT32_MIN)
         && (scaled <= INT32_MAX)) {

            batch->temperature.temperature_centi_c =
                (int32_t)scaled;

            batch->temperature.status =
                STATUS_OK;

        } else {
            batch->temperature.status =
                STATUS_INVALID_VALUE;
        }

    } else {
        batch->temperature.status =
            MapDriverError(temp_ret);
    }

    if (humidity_ret == 0) {

        int64_t scaled = 0;
        const Status conversion =
            BME280_Q31ConvertToScaledInteger(
                humidity_data.readings[0].humidity,
                humidity_data.shift, INT32_C(100), &scaled);

        batch->humidity.source = VALUE_SOURCE_MEASURED;

        if ((conversion == STATUS_OK)
         && (scaled >= 0)
         && ((uint64_t)scaled <= UINT16_MAX)) {

            batch->humidity.humidity_centi_pct =
                (uint16_t)scaled;

            batch->humidity.status =
                STATUS_OK;

        } else {
            batch->humidity.status =
                STATUS_INVALID_VALUE;
        }

    } else {
        batch->humidity.status =
            MapDriverError(humidity_ret);
    }

    if (pressure_ret == 0) {

        int64_t scaled = 0;
        const Status conversion =
            BME280_Q31ConvertToScaledInteger(
                pressure_data.readings[0].pressure,
                pressure_data.shift, INT32_C(1000), &scaled);

        batch->pressure.source = VALUE_SOURCE_MEASURED;

        if ((conversion == STATUS_OK)
         && (scaled >= 0)
         && ((uint64_t)scaled <= UINT32_MAX)) {

            batch->pressure.pressure_pa =
                (uint32_t)scaled;

            batch->pressure.status =
                STATUS_OK;

        } else {
            batch->pressure.status =
                STATUS_INVALID_VALUE;
        }

    } else {
        batch->pressure.status =
            MapDriverError(pressure_ret);
    }

unlock:
    k_mutex_unlock(&s_bme280_read_lock);
    return result;
}
