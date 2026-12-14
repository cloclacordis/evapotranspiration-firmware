/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/**
 * @file  deployment-config.h
 * @brief Weather station deployment parameters.
 */

#ifndef DEPLOYMENT_CONFIG_H
#define DEPLOYMENT_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Weather station geographical coordinates. */
#define CONFIG_LATITUDE_DEG (-20.0)  /**< FAO56, ex.8: 20°S, southern hemisphere. */
#define CONFIG_LATITUDE_MIN (0.0)    /**< FAO56, ex.8: 20°S, southern hemisphere. */
#define CONFIG_ELEVATION_M  (0.0)    /**< Sea level. */

/*
 * Fixed station offset, in minutes east of UTC.
 * Examples: UTC + 1 = 60; UTC - 5 = -300.
 */
#define CONFIG_STATION_UTC_OFFSET_MIN (0)  /**< Standard-time offset from UTC. */

/* Anemometer parameters above ground surface. */
#define CONFIG_WIND_HEIGHT_WMO_M (10.0)  /**< WMO standard: 10 m. */
#define CONFIG_WIND_HEIGHT_FAO_M (2.0)   /**< FAO56 standard: 2 m. */

/* Grass reference surface. */
#define CONFIG_CROP_KC  (1.00)  /**< Crop coefficient Kc mid. */

/*
 * Illuminance threshold for binary sunshine counter.
 * Uncalibrated proxy for WMO's 120 W/m^2 direct-irradiance sunshine threshold.
 *
 * Nota bene: lux is a different, global/photometric quantity.
 */
#define CONFIG_BRIGHT_LUX_THRESHOLD (20000.0)

/* Illuminance sensor polling period. */
#define CONFIG_SAMPLE_PERIOD_SEC (60U)

#ifdef __cplusplus
}
#endif

#endif /* DEPLOYMENT_CONFIG_H */
