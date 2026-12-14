/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file daily-cycle-calculation.c */

#include "daily-cycle-internal.h"

#include "02-providers/022-configurations/deployment-config.h"
#include "03-validation/034-math-utils/math-utils.h"

#include "04-calculation/043-vapour-pressure-calc/vapour-pressure-calc.h"
#include "04-calculation/047-evapotranspiration-calc/eto-calc.h"

Status DailyCycle_Calculate(DailyResults *results,
    const char **failed_step) {

    Status status = Calc_SaturationVapourPressure(
        results->temperature_data.T_mean_C,
        &results->e_tmean);

    if (status != STATUS_OK) {
        *failed_step = "Calc_SaturationVapourPressure";
        return status;
    }

    status = Calc_MeanSaturationVapourPressure(
        &results->temperature_data,
        &results->e_s);

    if (status != STATUS_OK) {
        *failed_step = "Calc_MeanSaturationVapourPressure";
        return status;
    }

    status = Calc_SlopeDelta(
        &results->temperature_data,
        &results->delta);

    if (status != STATUS_OK) {
        *failed_step = "Calc_SlopeDelta";
        return status;
    }

    status = Calc_AtmosphericParameters(
        &results->atmos_data,
        results->P_source_kPa);

    if (status != STATUS_OK) {
        *failed_step = "Calc_AtmosphericParameters";
        return status;
    }

    status = Calc_ActualVapourPressure(
        &results->ea_kpa,
        &results->temperature_data,
        &results->humidity_data);

    if (status != STATUS_OK) {
        *failed_step = "Calc_ActualVapourPressure";
        return status;
    }

    status = Calc_WindSpeedAt2m(
        results->wind_data.u_z_mean_m_s,
        results->wind_data.height_m,
        &results->u2);

    if (status != STATUS_OK) {
        *failed_step = "Calc_WindSpeedAt2m";
        return status;
    }

    status = DateProvider_Read(
        &results->date);

    if (status != STATUS_OK) {
        *failed_step = "DateProvider_Read";
        return status;
    }

    results->current_j = DayCalc_JFromDate(
        results->date.day,
        results->date.month,
        results->date.year);

    status = DayCalc_Update(
        &results->day_data,
        results->current_j,
        &results->location);

    if (status != STATUS_OK) {
        *failed_step = "DayCalc_Update";
        return status;
    }

    status = Calc_Ra(
        &results->ra_data,
        &results->day_data,
        &results->location);

    if (status != STATUS_OK) {
        *failed_step = "Calc_Ra";
        return status;
    }

    status = SolarRadiation_Calc(
        &results->angstrom,
        &results->solar_radiation,
        &results->ra_data,
        &results->day_data,
        &results->sunshine_data,
        &results->location);

    if (status != STATUS_OK) {
        *failed_step = "SolarRadiation_Calc";
        return status;
    }

    status = Calc_NetRadiation(
        &results->net_radiation,
        &results->temperature_data,
        &results->solar_radiation,
        results->ea_kpa);

    if (status != STATUS_OK) {
        *failed_step = "Calc_NetRadiation";
        return status;
    }

    status = Calc_ETo(
        results->delta,
        results->net_radiation.Rn_daily,
        ETO_G_DAILY_MJ_M2_DAY,
        results->atmos_data.gamma_kPa_per_C,
        results->temperature_data.T_mean_C,
        results->u2,
        results->e_s,
        results->ea_kpa,
        &results->eto_mm_day);

    if (status != STATUS_OK) {
        *failed_step = "Calc_ETo";
        return status;
    }

    status = Calc_ETc(
        results->eto_mm_day,
        CONFIG_CROP_KC,
        &results->etc_mm_day);

    if (status != STATUS_OK) {
        *failed_step = "Calc_ETc";
        return status;
    }

    return STATUS_OK;
}
