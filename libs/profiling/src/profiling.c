#include "profiling/profiling.h"

#include "pico/stdlib.h"

static const char *names[PROFILING_STOPWATCH_COUNT];
static uint32_t counts[PROFILING_STOPWATCH_COUNT];
static uint32_t sums_us[PROFILING_STOPWATCH_COUNT];
static uint32_t maxs_us[PROFILING_STOPWATCH_COUNT];
#if PROFILING_ENABLED
static uint64_t starts_us[PROFILING_STOPWATCH_COUNT];
#endif

void profiling_stopwatch_init(uint32_t id, const char *name)
{
    if (id >= PROFILING_STOPWATCH_COUNT)
        return;

    names[id] = name;
    counts[id] = 0;
    sums_us[id] = 0;
    maxs_us[id] = 0;
}

void profiling_reset(void)
{
    for (uint32_t id = 0; id < PROFILING_STOPWATCH_COUNT; id++)
    {
        counts[id] = 0;
        sums_us[id] = 0;
        maxs_us[id] = 0;
    }
}

#if PROFILING_ENABLED
void profiling_start(uint32_t id)
{
    if (id >= PROFILING_STOPWATCH_COUNT)
        return;

    starts_us[id] = time_us_64();
}

void profiling_stop(uint32_t id)
{
    if (id >= PROFILING_STOPWATCH_COUNT)
        return;

    uint32_t diff_us = (uint32_t)(time_us_64() - starts_us[id]);
    counts[id]++;
    sums_us[id] += diff_us;

    if (diff_us > maxs_us[id])
    {
        maxs_us[id] = diff_us;
    }
}
#endif

bool profiling_get(uint32_t id, profiling_result_t *result)
{
    if (id >= PROFILING_STOPWATCH_COUNT || names[id] == NULL || result == NULL)
        return false;

    result->name = names[id];
    result->count = counts[id];
    result->mean_us = counts[id] != 0 ? (float)sums_us[id] / (float)counts[id] : 0.0f;
    result->max_us = maxs_us[id];
    return true;
}
