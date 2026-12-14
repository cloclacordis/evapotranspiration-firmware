/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  daily-cycle-report.c
 * @brief Prints diagnostic acquisition status and EvapoCore calculation results.
 */

#include <stdio.h>
#include <inttypes.h>

#include "daily-cycle-report.h"

#include "02-providers/022-configurations/deployment-config.h"

#include "03-validation/031-value-source/value-source.h"
#include "03-validation/033-status/status.h"

#include "03-validation/034-math-utils/math-utils.h"

#define REPORT_LABEL_WIDTH (38)
#define REPORT_VALUE_WIDTH (12)
#define REPORT_SEPARATOR   " = "

static void PrintSection(const char *title) {
    (void)printf("\n=== %s ===\n", title);
}

static void PrintDouble(const char *label, const double value,
    const int precision, const char *unit) {

    if (unit != NULL) {

        (void)printf("%-*s%s%*.*f %s\n", REPORT_LABEL_WIDTH, label,
            REPORT_SEPARATOR, REPORT_VALUE_WIDTH, precision, value, unit);

    } else {

        (void)printf("%-*s%s%*.*f\n", REPORT_LABEL_WIDTH, label,
            REPORT_SEPARATOR, REPORT_VALUE_WIDTH, precision, value);
    }
}

static void PrintUint32(const char *label,
    const uint32_t value, const char *unit) {

    if (unit != NULL) {

        (void)printf("%-*s%s%*" PRIu32 " %s\n", REPORT_LABEL_WIDTH, label,
            REPORT_SEPARATOR, REPORT_VALUE_WIDTH, value, unit);

    } else {

        (void)printf("%-*s%s%*" PRIu32 "\n", REPORT_LABEL_WIDTH, label,
            REPORT_SEPARATOR, REPORT_VALUE_WIDTH, value);
    }
}

void PrintTrace(const DailyCycleTrace *trace) {
    if (trace == NULL) {
        return;
    }

    if (trace->measurement_provider_status != STATUS_OK) {
        (void)fprintf(
            stderr, "Air measurement provider failed: %s\n",
            Status_ToString(trace->measurement_provider_status));
    }

    if (trace->temperature_sample_status != STATUS_OK) {
        (void)fprintf(
            stderr, "Temperature sample status: %s\n",
            Status_ToString(trace->temperature_sample_status));
    }

    if (trace->humidity_sample_status != STATUS_OK) {
        (void)fprintf(
            stderr, "Humidity sample status: %s\n",
            Status_ToString(trace->humidity_sample_status));
    }
    
    if (trace->pressure_sample_status != STATUS_OK) {

        if (!trace->pressure_model_attempted) {

            (void)fprintf(
                stderr,
                "Pressure sample status: %s; elevation fallback not attempted.\n",
                Status_ToString(trace->pressure_sample_status));

        } else if (trace->pressure_model_status == STATUS_OK) {

            (void)fprintf(
                stderr,
                "Pressure sample status: %s; elevation model used.\n",
                Status_ToString(trace->pressure_sample_status));

        } else {

            (void)fprintf(
                stderr,
                "Pressure sample status: %s; elevation model failed (%s).\n",
                Status_ToString(trace->pressure_sample_status),
                Status_ToString(trace->pressure_model_status));
        }
    }

    if (trace->wind_read_status != STATUS_OK) {

        if (trace->wind_fallback_status == STATUS_OK) {
            (void)fprintf(
                stderr, "Wind read failed (%s); estimated fallback used.\n",
                Status_ToString(trace->wind_read_status));

        } else {

            (void)fprintf(
                stderr, "Wind read failed (%s); fallback failed (%s).\n",
                Status_ToString(trace->wind_read_status),
                Status_ToString(trace->wind_fallback_status));
        }
    }

    if (trace->lux_read_status != STATUS_OK) {
        (void)fprintf(
            stderr, "Illuminance read failed at sample %" PRIu32 ": %s\n",
            trace->lux_failed_sample_index,
            Status_ToString(trace->lux_read_status));
    }

    for (uint32_t i = 0U; i < trace->lux_sample_count; ++i) {
        (void)printf(
            "lux[%" PRIu32 "] = %.0f, source = %s\n",
            i, trace->lux_samples[i].lux,
            ValueSource_ToString(trace->lux_samples[i].source));
    }
}

void PrintReport(const DailyResults *results) {

    if (results == NULL) {
        return;
    }

    PrintTrace(&results->trace);

    /* Section: Data sources. */
    PrintSection("Data sources");

    (void)printf("%-*s%s%s\n", REPORT_LABEL_WIDTH, "Air temperature",
        REPORT_SEPARATOR, ValueSource_ToString(results->air_measurements.temperature.source));

    (void)printf("%-*s%s%s\n", REPORT_LABEL_WIDTH, "Air humidity",
        REPORT_SEPARATOR, ValueSource_ToString(results->air_measurements.humidity.source));

    (void)printf("%-*s%s%s\n", REPORT_LABEL_WIDTH, "Atmospheric pressure",
        REPORT_SEPARATOR, ValueSource_ToString(results->pressure_input_source));

    (void)printf("%-*s%s%s\n", REPORT_LABEL_WIDTH, "Wind speed",
        REPORT_SEPARATOR, ValueSource_ToString(results->wind_sample.source));

    (void)printf("%-*s%s%s\n", REPORT_LABEL_WIDTH, "Illuminance",
        REPORT_SEPARATOR, ValueSource_ToString(results->sunshine_data.source));

    /* Section: Air temperature and saturation vapour pressure. */
    PrintSection("Air temperature and saturation vapour pressure");

    PrintDouble("Tmin", results->temperature_data.T_min_C, 2, "C");
    PrintDouble("Tmax", results->temperature_data.T_max_C, 2, "C");
    PrintDouble("Tmean", results->temperature_data.T_mean_C, 2, "C");
    PrintDouble("e(Tmean)", results->e_tmean, 4, "kPa");
    PrintDouble("es", results->e_s, 4, "kPa");
    PrintDouble("delta", results->delta, 4, "kPa/C");

    /* Section: Atmospheric parameters. */
    PrintSection("Atmospheric parameters");

    PrintDouble("P", results->atmos_data.P_kPa, 2, "kPa");
    PrintDouble("gamma", results->atmos_data.gamma_kPa_per_C, 5, "kPa/C");
    PrintDouble("RHmax", results->humidity_data.RH_max, 2, "%");
    PrintDouble("RHmin", results->humidity_data.RH_min, 2, "%");
    PrintDouble("ea", results->ea_kpa, 4, "kPa");

    /* Section: Wind speed. */
    PrintSection("Wind speed");

    PrintDouble("Measurement height", results->wind_data.height_m, 1, "m");
    PrintDouble("Mean wind speed at z", results->wind_data.u_z_mean_m_s, 2, "m/s");
    PrintDouble("Wind speed at 2 m (Eq. 47)", results->u2, 2, "m/s");

    /* Section: Astronomy. */
    (void)printf("\n=== Astronomy, J = %u, latitude = %.4f rad (%.2f deg) ===\n",
        (unsigned)results->day_data.J, results->location.latitude_rad,
        results->location.latitude_rad * RAD_TO_DEG);

    PrintUint32("Day of year", (uint32_t)results->current_j, NULL);
    PrintDouble("Inverse relative distance", results->day_data.dr, 4, NULL);
    PrintDouble("Solar declination", results->day_data.delta_rad, 4, "rad");
    PrintDouble("Sunset hour angle", results->day_data.omega_s_rad, 4, "rad");
    PrintDouble("Daylight duration", results->day_data.N_hours, 2, "h");

    /* Section: Radiation. */
    PrintSection("Radiation");

    PrintDouble("Extraterrestrial radiation (Ra)", results->ra_data.Ra_daily, 2, "MJ m-2 day-1");
    PrintDouble("Angstrom a_s", results->angstrom.a_s, 2, NULL);
    PrintDouble("Angstrom b_s", results->angstrom.b_s, 2, NULL);
    PrintDouble("Solar radiation (Rs)", results->solar_radiation.Rs_daily, 2, "MJ m-2 day-1");
    PrintDouble("Clear-sky radiation (Rso)", results->solar_radiation.Rso_daily, 2, "MJ m-2 day-1");
    PrintDouble("Net shortwave radiation (Rns)", results->net_radiation.Rns_daily, 2, "MJ m-2 day-1");
    PrintDouble("Net longwave radiation (Rnl)", results->net_radiation.Rnl_daily, 2, "MJ m-2 day-1");
    PrintDouble("Net radiation (Rn)", results->net_radiation.Rn_daily, 2, "MJ m-2 day-1");

    /* Section: Sunshine duration proxy. */
    PrintSection("Sunshine duration proxy");

    PrintDouble("Illuminance threshold", CONFIG_BRIGHT_LUX_THRESHOLD, 0, "lx");
    PrintUint32("Nominal sampling interval", CONFIG_SAMPLE_PERIOD_SEC, "s");
    PrintUint32("Accepted samples", results->sunshine_data.total_samples, NULL);
    PrintUint32("Bright samples", results->sunshine_data.bright_samples, NULL);
    PrintDouble("Mock interval-equivalent duration", results->sunshine_data.n_hours, 2, "h");

    /* Section: Evapotranspiration (diagnostic estimate). */
    PrintSection("Evapotranspiration (diagnostic estimate)");

    PrintDouble("Reference ETo", results->eto_mm_day, 3, "mm/day");
    PrintDouble("Crop coefficient Kc", CONFIG_CROP_KC, 2, NULL);
    PrintDouble("Crop ETc", results->etc_mm_day, 3, "mm/day");
}
