/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText:  2026 Tim Alexeenko */

/** @file daily-cycle-internal.h */

#ifndef DAILY_CYCLE_INTERNAL_H
#define DAILY_CYCLE_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "daily-cycle.h"
#include "03-validation/033-status/status.h"

Status DailyCycle_Initialize(DailyResults *results,
    const char **failed_step);

Status DailyCycle_Acquire(DailyResults *results,
    const char **failed_step);

Status DailyCycle_Calculate(DailyResults *results,
    const char **failed_step);

#ifdef __cplusplus
}
#endif

#endif /* DAILY_CYCLE_INTERNAL_H */
