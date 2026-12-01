/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file daily-cycle-acquisition.c */

#include <stddef.h>

#include "daily-cycle-internal.h"

#include "../02-providers/022-configurations/deployment-config.h"
#include "../04-calculation/044-atmospheric-calc/atm-pressure-model.h"

Status DailyCycle_Initialize(DailyResults *results, const char **failed_step) {
    Status status = AirTemperature_Init(&results->temperature_data);

    if (status != STATUS_OK) {
        *failed_step = "AirTemperature_Init";
        return status;
    }

    status = AirHumidity_Init(&results->humidity_data);

    if (status != STATUS_OK) {
        *failed_step = "AirHumidity_Init";
        return status;
    }

    status = AtmosphericData_Init(&results->atmos_data);

    if (status != STATUS_OK) {
        *failed_step = "AtmosphericData_Init";
        return status;
    }

    status = WindSpeed_Init(&results->wind_data);

    if (status != STATUS_OK) {
        *failed_step = "WindSpeed_Init";
        return status;
    }

    status = Location_Init(&results->location);

    if (status != STATUS_OK) {
        *failed_step = "Location_Init";
        return status;
    }

    status = DayCalc_Init(&results->day_data);

    if (status != STATUS_OK) {
        *failed_step = "DayCalc_Init";
        return status;
    }

    status = RaCalc_Init(&results->ra_data);

    if (status != STATUS_OK) {
        *failed_step = "RaCalc_Init";
        return status;
    }

    status = AngstromValues_Default(&results->angstrom);
    
    if (status != STATUS_OK) {
        *failed_step = "AngstromValues_Default";
        return status;
    }

    status = SolarRadiation_Init(&results->solar_radiation);

    if (status != STATUS_OK) {
        *failed_step = "SolarRadiation_Init";
        return status;
    }

    status = NetRadiation_Init(&results->net_radiation);

    if (status != STATUS_OK) {
        *failed_step = "NetRadiation_Init";
        return status;
    }

    status = SunshineLux_Init(&results->sunshine_data,
        CONFIG_BRIGHT_LUX_THRESHOLD, CONFIG_SAMPLE_PERIOD_SEC);

    if (status != STATUS_OK) {
        *failed_step = "SunshineLux_Init";
        return status;
    }

    return STATUS_OK;
}

Status DailyCycle_Acquire(DailyResults *results, const char **failed_step) {
    Status status = Temperature_ReadInstant(&results->t_sample);
    results->trace.temperature_read_status = status;

    if (status != STATUS_OK) {
        *failed_step = "Temperature_ReadInstant";
        return status;
    }

    status = AirTemperature_Update(&results->temperature_data,
        (double)results->t_sample.temperature_centi_c / 100.0,
        results->t_sample.timestamp_utc_s);

    if (status != STATUS_OK) {
        *failed_step = "AirTemperature_Update";
        return status;
    }

    status = Humidity_ReadInstant(&results->humidity_sample);
    results->trace.humidity_read_status = status;

    if (status != STATUS_OK) {
        *failed_step = "Humidity_ReadInstant";
        return status;
    }

    status = AirHumidity_Update(&results->humidity_data,
        (double)results->humidity_sample.relative_humidity_centi_pct / 100.0,
        results->humidity_sample.timestamp_utc_s);

    if (status != STATUS_OK) {
        *failed_step = "AirHumidity_Update";
        return status;
    }

    results->pressure_source = VALUE_SOURCE_UNAVAILABLE;
    results->P_source_kPa = 0.0;

    status = Pressure_ReadInstant(&results->pressure_sample);
    results->trace.pressure_read_status = status;

    if (status == STATUS_OK) {
        results->P_source_kPa = (double)results->pressure_sample.pressure_pa / 1000.0;
        results->pressure_source = results->pressure_sample.source;
    } else {
        status = Calc_PressureFromElevation(results->location.elevation_m,
            &results->P_source_kPa);

        results->trace.pressure_model_status = status;

        if (status != STATUS_OK) {
            *failed_step = "Calc_PressureFromElevation";
            return status;
        }

        results->pressure_source = VALUE_SOURCE_MODELLED;
    }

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

    status = WindSpeed_Update(&results->wind_data, results->wind_sample.speed_m_s,
        results->wind_sample.height_m, results->wind_sample.timestamp_utc_s);

    if (status != STATUS_OK) {
        *failed_step = "WindSpeed_Update";
        return status;
    }

    /* Host demonstration only; hardware sampling will feed this accumulator periodically. */
    for (uint32_t i = 0U; i < DAILY_CYCLE_MOCK_LUX_SAMPLE_COUNT; ++i) {
        status = SunshineLux_ReadInstant(&results->lux_sample);
        results->trace.lux_read_status = status;

        if (status != STATUS_OK) {
            results->trace.lux_failed_sample_index = i;
            *failed_step = "SunshineLux_ReadInstant";
            return status;
        }

        status = SunshineLux_Update(&results->sunshine_data,
            results->lux_sample.lux, results->lux_sample.source);

        if (status != STATUS_OK) {
            *failed_step = "SunshineLux_Update";
            return status;
        }

        results->trace.lux_samples[results->trace.lux_sample_count] = results->lux_sample;
        results->trace.lux_sample_count++;
    }

    status = SunshineLux_FinalizeDay(&results->sunshine_data);

    if (status != STATUS_OK) {
        *failed_step = "SunshineLux_FinalizeDay";
        return status;
    }

    return STATUS_OK;
}
