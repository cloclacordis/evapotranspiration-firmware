/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  daily-cycle.h
 * @brief Data exchanged by the synchronous (diagnostic) daily-cycle orchestration.
 */

#ifndef DAILY_CYCLE_H
#define DAILY_CYCLE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#include "01-measurement/016-air-measurement-batch/air-measurement-batch.h"

#include "01-measurement/014-sunshine-lux-read/sunshine-lux-read.h"
#include "01-measurement/015-wind-speed-read/wind-speed-read.h"

#include "02-providers/021-date-provider/date-provider.h"

#include "03-validation/033-status/status.h"
#include "03-validation/031-value-source/value-source.h"

#include "04-calculation/041-air-temperature-calc/air-temperature-calc.h"
#include "04-calculation/042-air-humidity-calc/air-humidity-calc.h"
#include "04-calculation/044-atmospheric-calc/psychrometric-calc.h"

#include "04-calculation/045-radiation-calc/geolocation-calc.h"
#include "04-calculation/045-radiation-calc/day-in-year-calc.h"
#include "04-calculation/045-radiation-calc/sunshine-lux-calc.h"

#include "04-calculation/045-radiation-calc/extrater-radiation-calc.h"
#include "04-calculation/045-radiation-calc/solar-radiation-calc.h"
#include "04-calculation/045-radiation-calc/net-radiation-calc.h"

#include "04-calculation/046-wind-speed-calc/wind-speed-calc.h"

/* Number of simulated illuminance samples in one host diagnostic run. */
#define DAILY_CYCLE_MOCK_LUX_SAMPLE_COUNT (12U)

typedef struct {
    Status            measurement_provider_status;
    Status            temperature_sample_status;
    Status            humidity_sample_status;
    Status            pressure_sample_status;
    Status            pressure_model_status;
    Status            wind_read_status;
    Status            wind_fallback_status;
    Status            lux_read_status;
    uint32_t          lux_failed_sample_index;
    uint32_t          lux_sample_count;
    bool              pressure_model_attempted;
    SunshineLuxSample lux_samples[DAILY_CYCLE_MOCK_LUX_SAMPLE_COUNT];
} DailyCycleTrace;

typedef struct {
    AirMeasurementBatch air_measurements;
    AirTemperatureData  temperature_data;
    AirHumidityData     humidity_data;
    ValueSource         pressure_input_source;
    AtmosphericData     atmos_data;
    WindSpeedSample     wind_sample;
    WindSpeedData       wind_data;
    SunshineLuxSample   lux_sample;
    SunshineLuxData     sunshine_data;
    LocationData        location;
    DayData             day_data;
    DateData            date;
    RaData              ra_data;
    AngstromValues      angstrom;
    SolarRadiationData  solar_radiation;
    NetRadiationData    net_radiation;
    DailyCycleTrace     trace;
    uint16_t            current_j;
    double              e_tmean;
    double              e_s;
    double              delta;
    double              ea_kpa;
    double              P_source_kPa;
    double              u2;
    double              eto_mm_day;
    double              etc_mm_day;
} DailyResults;

/**
 * @brief Runs one synchronous measurement and FAO-56 calculation cycle.
 *
 * The selected measurement provider supplies air temperature, humidity
 * and pressure. Host builds use simulated samples; Zephyr builds use
 * the configured platform provider.
 *
 * Wind and illuminance remain simulated in the current implementation.
 * This cycle is diagnostic and does not represent a complete daily
 * meteorological observation period.
 *
 * @param[out] results      Result and diagnostic storage. Must not be NULL.
 * @param[out] failed_step  Receives the failing operation name or "OK".
 *                          Must not be NULL.
 */
Status RunDailyCycle(DailyResults *results, const char **failed_step);

#ifdef __cplusplus
}
#endif

#endif /* DAILY_CYCLE_H */
