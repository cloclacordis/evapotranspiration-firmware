/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  daily-cycle-acquisition.c
 * @brief Acquires one meteorological batch, feeds the (diagnostic) accumulators.
 */

#include <stddef.h>

#include "daily-cycle-internal.h"

#include "02-providers/022-configurations/deployment-config.h"

#include "01-measurement/016-air-measurement-batch/air-measurement-provider.h"
#include "04-calculation/044-atmospheric-calc/atm-pressure-model.h"

#include "02-providers/023-time/time-provider.h"
#include "03-validation/031-value-source/value-source.h"

Status DailyCycle_Initialize(DailyResults *results,
    const char **failed_step) {

    Status status = AirTemperature_Init(
        &results->temperature_data);

    if (status != STATUS_OK) {
        *failed_step = "AirTemperature_Init";
        return status;
    }

    status = AirHumidity_Init(
        &results->humidity_data);

    if (status != STATUS_OK) {
        *failed_step = "AirHumidity_Init";
        return status;
    }

    status = AtmosphericData_Init(
        &results->atmos_data);

    if (status != STATUS_OK) {
        *failed_step = "AtmosphericData_Init";
        return status;
    }

    status = WindSpeed_Init(
        &results->wind_data);

    if (status != STATUS_OK) {
        *failed_step = "WindSpeed_Init";
        return status;
    }

    status = Location_Init(
        &results->location);

    if (status != STATUS_OK) {
        *failed_step = "Location_Init";
        return status;
    }

    status = DayCalc_Init(
        &results->day_data);

    if (status != STATUS_OK) {
        *failed_step = "DayCalc_Init";
        return status;
    }

    status = RaCalc_Init(
        &results->ra_data);

    if (status != STATUS_OK) {
        *failed_step = "RaCalc_Init";
        return status;
    }

    status = AngstromValues_Default(
        &results->angstrom);
    
    if (status != STATUS_OK) {
        *failed_step = "AngstromValues_Default";
        return status;
    }

    status = SolarRadiation_Init(
        &results->solar_radiation);

    if (status != STATUS_OK) {
        *failed_step = "SolarRadiation_Init";
        return status;
    }

    status = NetRadiation_Init(
        &results->net_radiation);

    if (status != STATUS_OK) {
        *failed_step = "NetRadiation_Init";
        return status;
    }

    status = SunshineLux_Init(
        &results->sunshine_data,
        CONFIG_BRIGHT_LUX_THRESHOLD,
        CONFIG_SAMPLE_PERIOD_SEC);

    if (status != STATUS_OK) {
        *failed_step = "SunshineLux_Init";
        return status;
    }

    return STATUS_OK;
}

Status DailyCycle_Acquire(DailyResults *results,
    const char **failed_step) {

    Status status;

    results->trace.pressure_model_attempted = false;
    results->trace.pressure_model_status = STATUS_UNAVAILABLE;

    results->pressure_input_source = VALUE_SOURCE_UNAVAILABLE;
    results->P_source_kPa = 0.0;

    const Status provider_status =
        AirMeasurementProvider_ReadBatch(&results->air_measurements);

    results->trace.measurement_provider_status = provider_status;

    /* Validates each channel independently. */
    Status temperature_status =
        Temperature_ValidateSample(&results->air_measurements.temperature);

    Status humidity_status =
        Humidity_ValidateSample(&results->air_measurements.humidity);

    const Status pressure_status =
        Pressure_ValidateSample(&results->air_measurements.pressure);

    /*
     * Legacy accumulators require usable UTC timestamps:
     * `TRUSTED` or the same-boot `HOLDOVER`.
     */
    if ((temperature_status == STATUS_OK) &&
        (results->air_measurements.temperature.timestamp.quality ==
         MEASUREMENT_TIME_UNAVAILABLE)) {

        temperature_status = STATUS_UNAVAILABLE;
    }

    if ((humidity_status == STATUS_OK) &&
        (results->air_measurements.humidity.timestamp.quality ==
         MEASUREMENT_TIME_UNAVAILABLE)) {

        humidity_status = STATUS_UNAVAILABLE;
    }

    results->trace.temperature_sample_status = temperature_status;
    results->trace.humidity_sample_status = humidity_status;
    results->trace.pressure_sample_status = pressure_status;

    /* Updates temperature only when the complete batch is valid. */
    if ((provider_status == STATUS_OK) &&
        (temperature_status == STATUS_OK)) {

        status = AirTemperature_Update(
            &results->temperature_data,
            (double)results->air_measurements.temperature.temperature_centi_c / 100.0,
            results->air_measurements.temperature.timestamp.utc_sec);

        if (status != STATUS_OK) {
            *failed_step = "AirTemperature_Update";
            return status;
        }
    }

    /* Updates humidity only when the complete batch is valid. */
    if ((provider_status == STATUS_OK) &&
        (humidity_status == STATUS_OK)) {

        status = AirHumidity_Update(
            &results->humidity_data,
            (double)results->air_measurements.humidity.humidity_centi_pct / 100.0,
            results->air_measurements.humidity.timestamp.utc_sec);

        if (status != STATUS_OK) {
            *failed_step = "AirHumidity_Update";
            return status;
        }
    }

    /*
     * Pressure priority:
     * 1. Valid measured pressure.
     * 2. FAO-56 Eq. 7 using deployment elevation.
     * 3. UNAVAILABLE.
     *
     * A provider-wide failure also makes measured pressure unavailable,
     * but does not prevent the independent elevation fallback.
     */
    if ((provider_status == STATUS_OK) &&
        (pressure_status == STATUS_OK)) {

        results->P_source_kPa =
            (double)results->air_measurements.pressure.pressure_pa / 1000.0;

        results->pressure_input_source =
            results->air_measurements.pressure.source;

    } else {

        results->trace.pressure_model_attempted = true;

        status = Calc_PressureFromElevation(
            results->location.elevation_m,
            &results->P_source_kPa);

        results->trace.pressure_model_status = status;

        if (status == STATUS_OK) {
            results->pressure_input_source = VALUE_SOURCE_MODELLED;
        }
    }

    /*
     * Preserves the original provider-wide error after
     * attempting the independent pressure fallback.
     */
    if (provider_status != STATUS_OK) {
        *failed_step = "AirMeasurementProvider_ReadBatch";
        return provider_status;
    }

    if (temperature_status != STATUS_OK) {
        *failed_step = "Temperature_ValidateSample";
        return temperature_status;
    }

    if (humidity_status != STATUS_OK) {
        *failed_step = "Humidity_ValidateSample";
        return humidity_status;
    }

    if ((pressure_status != STATUS_OK) &&
        (results->trace.pressure_model_status != STATUS_OK)) {

        *failed_step = "Calc_PressureFromElevation";
        return results->trace.pressure_model_status;
    }

    /* Wind speed acquisition and fallback. */
    status = WindSpeed_ReadInstant(&results->wind_sample);
    results->trace.wind_read_status = status;

    if (status != STATUS_OK) {

        status = WindSpeed_ReadFallback(&results->wind_sample);
        results->trace.wind_fallback_status = status;

        if (status != STATUS_OK) {
            *failed_step = "WindSpeed_ReadFallback";
            return status;
        }
    }

    status = WindSpeed_Update(
        &results->wind_data,
        results->wind_sample.speed_m_s,
        results->wind_sample.height_m,
        results->wind_sample.timestamp_utc_s);

    if (status != STATUS_OK) {
        *failed_step = "WindSpeed_Update";
        return status;
    }

    /*
     * Diagnostic simulation only.
     * MCU sampling will feed this accumulator periodically.
     */
    for (uint32_t i = 0U; i < DAILY_CYCLE_MOCK_LUX_SAMPLE_COUNT; ++i) {

        status = SunshineLux_ReadInstant(&results->lux_sample);
        results->trace.lux_read_status = status;

        if (status != STATUS_OK) {
            results->trace.lux_failed_sample_index = i;
            *failed_step = "SunshineLux_ReadInstant";
            return status;
        }

        status = SunshineLux_Update(
            &results->sunshine_data,
            results->lux_sample.lux,
            results->lux_sample.source);

        if (status != STATUS_OK) {
            *failed_step = "SunshineLux_Update";
            return status;
        }

        results->trace.lux_samples[results->trace.lux_sample_count] =
            results->lux_sample;

        results->trace.lux_sample_count++;
    }

    status = SunshineLux_FinalizeDay(
        &results->sunshine_data);

    if (status != STATUS_OK) {
        *failed_step = "SunshineLux_FinalizeDay";
        return status;
    }

    return STATUS_OK;
}
