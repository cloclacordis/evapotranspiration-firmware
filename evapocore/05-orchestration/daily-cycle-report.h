/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file daily-cycle-report.h */

#ifndef DAILY_CYCLE_REPORT_H
#define DAILY_CYCLE_REPORT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "daily-cycle.h"

/** @brief Writes acquisition diagnostics and a cycle report to `stdio`. */
void PrintTrace(const DailyCycleTrace *trace);
void PrintReport(const DailyResults *results);

#ifdef __cplusplus
}
#endif

#endif /* DAILY_CYCLE_REPORT_H */
