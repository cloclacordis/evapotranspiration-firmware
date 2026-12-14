/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  measurement-test.c
 * @brief Tests validation and reset behavior for air measurement samples.
 */

#include <stdint.h>
#include <string.h>

#include <unity.h>

#include "02-providers/023-time/time-provider.h"

#include "01-measurement/016-air-measurement-batch/air-measurement-batch.h"

#include "01-measurement/011-air-temperature-read/air-temperature-read.h"
#include "01-measurement/012-air-humidity-read/air-humidity-read.h"
#include "01-measurement/013-atm-pressure-read/atm-pressure-read.h"

#include "03-validation/031-value-source/value-source.h"
#include "03-validation/033-status/status.h"

void setUp(void) {}
void tearDown(void) {}

static MeasurementTimestamp MakeTrustedTimestamp(void) {

    const MeasurementTimestamp timestamp = {
        .monotonic_ms = UINT64_C(123456),
        .utc_sec = UINT32_C(1796640000),
        .quality = MEASUREMENT_TIME_TRUSTED
    };

    return timestamp;
}

static void test_valid_samples_are_accepted_without_copying(void) {

    const MeasurementTimestamp timestamp = MakeTrustedTimestamp();

    TemperatureSample temperature = {
        .temperature_centi_c = INT32_C(2345),
        .timestamp = timestamp,
        .source = VALUE_SOURCE_MEASURED,
        .status = STATUS_OK
    };

    HumiditySample humidity = {
        .humidity_centi_pct = UINT16_C(4567),
        .timestamp = timestamp,
        .source = VALUE_SOURCE_MEASURED,
        .status = STATUS_OK
    };

    PressureSample pressure = {
        .pressure_pa = UINT32_C(99850),
        .timestamp = timestamp,
        .source = VALUE_SOURCE_MEASURED,
        .status = STATUS_OK
    };

    TEST_ASSERT_EQUAL_INT(STATUS_OK, Temperature_ValidateSample(&temperature));
    TEST_ASSERT_EQUAL_INT(STATUS_OK, Humidity_ValidateSample(&humidity));
    TEST_ASSERT_EQUAL_INT(STATUS_OK, Pressure_ValidateSample(&pressure));

    TEST_ASSERT_EQUAL_INT32(2345, temperature.temperature_centi_c);
    TEST_ASSERT_EQUAL_UINT16(4567U, humidity.humidity_centi_pct);
    TEST_ASSERT_EQUAL_UINT32(99850U, pressure.pressure_pa);

    TEST_ASSERT_EQUAL_UINT64(timestamp.monotonic_ms, temperature.timestamp.monotonic_ms);
    TEST_ASSERT_EQUAL_UINT32(timestamp.utc_sec, humidity.timestamp.utc_sec);
    TEST_ASSERT_EQUAL_UINT32(timestamp.utc_sec, pressure.timestamp.utc_sec);

    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_MEASURED, temperature.source);
    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_MEASURED, humidity.source);
    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_MEASURED, pressure.source);
}

static void test_channel_validation_failures_are_independent(void) {

    const MeasurementTimestamp timestamp = MakeTrustedTimestamp();

    TemperatureSample temperature = {
        .temperature_centi_c = INT32_C(2000),
        .timestamp = timestamp,
        .source = VALUE_SOURCE_MEASURED,
        .status = STATUS_OK
    };

    HumiditySample humidity = {
        .humidity_centi_pct = UINT16_C(10100),
        .timestamp = timestamp,
        .source = VALUE_SOURCE_MEASURED,
        .status = STATUS_OK
    };

    PressureSample pressure = {
        .pressure_pa = UINT32_C(101300),
        .timestamp = timestamp,
        .source = VALUE_SOURCE_MEASURED,
        .status = STATUS_OK
    };

    TEST_ASSERT_EQUAL_INT(STATUS_OK, Temperature_ValidateSample(&temperature));
    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, Humidity_ValidateSample(&humidity));
    TEST_ASSERT_EQUAL_INT(STATUS_OK, Pressure_ValidateSample(&pressure));

    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, humidity.status);
    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_MEASURED, humidity.source);
    TEST_ASSERT_EQUAL_UINT32(UINT32_C(101300), pressure.pressure_pa);
}

static void test_channel_range_boundaries(void) {

    TemperatureSample temperature_min = {
        .temperature_centi_c = INT32_C(-10000),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    TemperatureSample temperature_max = {
        .temperature_centi_c = INT32_C(10000),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    TemperatureSample temperature_outside = {
        .temperature_centi_c = INT32_C(10001),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    HumiditySample humidity_max = {
        .humidity_centi_pct = UINT16_C(10000),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    HumiditySample humidity_outside = {
        .humidity_centi_pct = UINT16_C(10001),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    PressureSample pressure_min = {
        .pressure_pa = UINT32_C(30000),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    PressureSample pressure_max = {
        .pressure_pa = UINT32_C(120000),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    PressureSample pressure_outside = {
        .pressure_pa = UINT32_C(120001),
        .status = STATUS_OK,
        .source = VALUE_SOURCE_MEASURED
    };

    TEST_ASSERT_EQUAL_INT(STATUS_OK, Temperature_ValidateSample(&temperature_min));
    TEST_ASSERT_EQUAL_INT(STATUS_OK, Temperature_ValidateSample(&temperature_max));
    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, Temperature_ValidateSample(&temperature_outside));

    TEST_ASSERT_EQUAL_INT(STATUS_OK, Humidity_ValidateSample(&humidity_max));
    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, Humidity_ValidateSample(&humidity_outside));

    TEST_ASSERT_EQUAL_INT(STATUS_OK, Pressure_ValidateSample(&pressure_min));
    TEST_ASSERT_EQUAL_INT(STATUS_OK, Pressure_ValidateSample(&pressure_max));
    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, Pressure_ValidateSample(&pressure_outside));
}

static void test_provider_error_is_preserved_by_validation(void) {

    TemperatureSample temperature = {
        .temperature_centi_c = INT32_C(2000),
        .source = VALUE_SOURCE_UNAVAILABLE,
        .status = STATUS_UNAVAILABLE
    };

    TEST_ASSERT_EQUAL_INT(STATUS_UNAVAILABLE, Temperature_ValidateSample(&temperature));
    TEST_ASSERT_EQUAL_INT(STATUS_UNAVAILABLE, temperature.status);
    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_UNAVAILABLE, temperature.source);
}

static void test_success_with_unavailable_source_is_rejected(void) {

    PressureSample pressure = {
        .pressure_pa = UINT32_C(101300),
        .source = VALUE_SOURCE_UNAVAILABLE,
        .status = STATUS_OK
    };

    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, Pressure_ValidateSample(&pressure));
    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE, pressure.status);
}

static void test_null_samples_are_rejected(void) {

    TEST_ASSERT_EQUAL_INT(STATUS_NULL_POINTER, Temperature_ValidateSample(NULL));
    TEST_ASSERT_EQUAL_INT(STATUS_NULL_POINTER, Humidity_ValidateSample(NULL));
    TEST_ASSERT_EQUAL_INT(STATUS_NULL_POINTER, Pressure_ValidateSample(NULL));
}

static void test_batch_reset_marks_all_samples_unavailable(void) {

    AirMeasurementBatch batch;
    (void)memset(&batch, 0xA5, sizeof(batch));

    AirMeasurementBatch_Reset(&batch);

    TEST_ASSERT_EQUAL_INT(STATUS_UNAVAILABLE, batch.temperature.status);
    TEST_ASSERT_EQUAL_INT(STATUS_UNAVAILABLE, batch.humidity.status);
    TEST_ASSERT_EQUAL_INT(STATUS_UNAVAILABLE, batch.pressure.status);

    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_UNAVAILABLE, batch.temperature.source);
    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_UNAVAILABLE, batch.humidity.source);
    TEST_ASSERT_EQUAL_INT(VALUE_SOURCE_UNAVAILABLE, batch.pressure.source);

    TEST_ASSERT_EQUAL_INT(MEASUREMENT_TIME_UNAVAILABLE, batch.temperature.timestamp.quality);
    TEST_ASSERT_EQUAL_INT(MEASUREMENT_TIME_UNAVAILABLE, batch.humidity.timestamp.quality);
    TEST_ASSERT_EQUAL_INT(MEASUREMENT_TIME_UNAVAILABLE, batch.pressure.timestamp.quality);
}

static void test_holdover_utc_extrapolation(void) {

    uint32_t utc_sec = UINT32_C(0);
    const uint32_t sync_utc = UINT32_C(1796640000);

    TEST_ASSERT_EQUAL_INT(STATUS_OK,
        MeasurementTime_ExtrapolateUTC(
            sync_utc, UINT64_C(1000),
            UINT64_C(1999), &utc_sec));

    TEST_ASSERT_EQUAL_UINT32(sync_utc, utc_sec);

    TEST_ASSERT_EQUAL_INT(STATUS_OK,
        MeasurementTime_ExtrapolateUTC(
            sync_utc, UINT64_C(1000),
            UINT64_C(2000), &utc_sec));

    TEST_ASSERT_EQUAL_UINT32(sync_utc + UINT32_C(1), utc_sec);

    TEST_ASSERT_EQUAL_INT(STATUS_INVALID_VALUE,
        MeasurementTime_ExtrapolateUTC(
            sync_utc, UINT64_C(2000),
            UINT64_C(1999), &utc_sec));

    TEST_ASSERT_EQUAL_INT(STATUS_UNAVAILABLE,
        MeasurementTime_ExtrapolateUTC(
            TIME_PROVIDER_MAX_EPOCH,
            UINT64_C(0), UINT64_C(1000), &utc_sec));

    TEST_ASSERT_EQUAL_INT(STATUS_NULL_POINTER,
        MeasurementTime_ExtrapolateUTC(
            sync_utc, UINT64_C(0),
            UINT64_C(0), NULL));
}

int main(void) {

    UNITY_BEGIN();

    RUN_TEST(test_valid_samples_are_accepted_without_copying);
    RUN_TEST(test_channel_validation_failures_are_independent);
    RUN_TEST(test_channel_range_boundaries);
    RUN_TEST(test_provider_error_is_preserved_by_validation);
    RUN_TEST(test_success_with_unavailable_source_is_rejected);
    RUN_TEST(test_null_samples_are_rejected);
    RUN_TEST(test_batch_reset_marks_all_samples_unavailable);
    RUN_TEST(test_holdover_utc_extrapolation);

    return UNITY_END();
}
