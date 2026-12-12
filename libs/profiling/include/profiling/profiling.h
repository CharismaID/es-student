#pragma once

#include <stdbool.h>
#include <stdint.h>

// По умолчанию профилирование включено
#ifndef PROFILING_ENABLED
#define PROFILING_ENABLED 1
#endif

// Число ячеек секундомеров: базовых пять (loop, command, led, button, pi),
// проекты модуля 3 добавляют свои задачи (telemetry и др.)
#define PROFILING_STOPWATCH_COUNT 7

// Сумма замеров одного секундомера хранится в 32 битах: это дешевле,
// и сумма переполнится только через 71 минуту работы секундомера.
typedef struct
{
    const char *name;
    uint32_t count;
    float mean_us;
    uint32_t max_us;
} profiling_result_t;

void profiling_stopwatch_init(uint32_t id, const char *name);

void profiling_reset(void);

#if PROFILING_ENABLED
void profiling_start(uint32_t id);
void profiling_stop(uint32_t id);
#else
// профилирование выключено: вызовы ничего не делают
#define profiling_start(id) ((void)0)
#define profiling_stop(id) ((void)0)
#endif

// false — секундомер с таким номером не заведён
bool profiling_get(uint32_t id, profiling_result_t *result);
