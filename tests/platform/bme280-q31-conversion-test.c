/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file bme-q31-conversion-test.c */

#include <stddef.h>
#include "unity.h"

#include "03-validation/033-status/status.h"
#include "../platform/zephyr/include/bme280-q31-conversion.h"

void setUp(void) {}
void tearDown(void) {}

static void AssertConversion(const int32_t q31_value, const int8_t shift,
    const int32_t scale, const int64_t expected) {

    int64_t actual = INT64_C(123456789);

    const Status status =
        BME280_Q31ConvertToScaledInteger(
            q31_value, shift, scale, &actual);

    TEST_ASSERT_EQUAL_INT(STATUS_OK, status);
    TEST_ASSERT_EQUAL_INT64(expected, actual);
}

/* Temperature: Q15.16 representation. */
static void test_temperature_conversion(void) {

    AssertConversion(INT32_C(655360), 16, 100, INT64_C(2000));
    AssertConversion(-INT32_C(167936), 16, 100, -INT64_C(513));

    AssertConversion(-INT32_C(1310720), 16, 100, -INT64_C(4000));
    AssertConversion(INT32_C(2785280), 16, 100, INT64_C(8500));
}

/* Humidity: Q21.10 representation. */
static void test_humidity_conversion(void) {

    AssertConversion(INT32_C(102400), 21, 100, INT64_C(10000));
}

/* Pressure: Q23.8 representation, kPa converted to Pa. */
static void test_pressure_conversion(void) {

    AssertConversion(INT32_C(7680), 23, 1000, INT64_C(30000));
    AssertConversion(INT32_C(25984), 23, 1000, INT64_C(101500));
    AssertConversion(INT32_C(28160), 23, 1000, INT64_C(110000));
}

/* Exact half values must be rounded away from zero. */
static void test_rounding_half_away_from_zero(void) {

    AssertConversion(INT32_C(1), 30, 1, INT64_C(1));
    AssertConversion(-INT32_C(1), 30, 1, -INT64_C(1));
}

/* Checks values immediately below and above the rounding threshold. */
static void test_rounding_boundaries(void) {

    AssertConversion(INT32_C(163), 16, 100, INT64_C(0));
    AssertConversion(INT32_C(164), 16, 100, INT64_C(1));

    AssertConversion(-INT32_C(163), 16, 100, INT64_C(0));
    AssertConversion(-INT32_C(164), 16, 100, -INT64_C(1));
}

/* Input type boundaries. */
static void test_q31_input_boundaries(void) {

    AssertConversion(INT32_MIN, 16, 100, -INT64_C(6553600));
    AssertConversion(INT32_MAX, 16, 100, INT64_C(6553600));
}

/* Invalid arguments must not modify the output. */
static void test_invalid_arguments(void) {

    int64_t actual = INT64_C(123456789);

    TEST_ASSERT_EQUAL_INT(
        STATUS_INVALID_VALUE,
        BME280_Q31ConvertToScaledInteger(
            0, (int8_t)-1, 100, &actual));

    TEST_ASSERT_EQUAL_INT64(INT64_C(123456789), actual);

    TEST_ASSERT_EQUAL_INT(
        STATUS_INVALID_VALUE,
        BME280_Q31ConvertToScaledInteger(
            0, 31, 100, &actual));

    TEST_ASSERT_EQUAL_INT64(INT64_C(123456789), actual);

    TEST_ASSERT_EQUAL_INT(
        STATUS_INVALID_VALUE,
        BME280_Q31ConvertToScaledInteger(
            0, 16, 0, &actual));

    TEST_ASSERT_EQUAL_INT64(INT64_C(123456789), actual);

    TEST_ASSERT_EQUAL_INT(
        STATUS_INVALID_VALUE,
        BME280_Q31ConvertToScaledInteger(
            0, 16, -1, &actual));

    TEST_ASSERT_EQUAL_INT64(INT64_C(123456789), actual);
}

/* NULL output pointer is a pointer contract violation. */
static void test_null_output_pointer(void) {

    TEST_ASSERT_EQUAL_INT(
        STATUS_NULL_POINTER,
        BME280_Q31ConvertToScaledInteger(
            0, 16, 100, NULL));
}

int main(void) {

    UNITY_BEGIN();

    RUN_TEST(test_temperature_conversion);
    RUN_TEST(test_humidity_conversion);
    RUN_TEST(test_pressure_conversion);
    RUN_TEST(test_rounding_half_away_from_zero);
    RUN_TEST(test_rounding_boundaries);
    RUN_TEST(test_q31_input_boundaries);
    RUN_TEST(test_invalid_arguments);
    RUN_TEST(test_null_output_pointer);

    return UNITY_END();
}
