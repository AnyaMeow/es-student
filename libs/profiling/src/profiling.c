#include "profiling/profiling.h"

#if PROFILING_ENABLED

#include <stddef.h>
#include "pico/time.h"

typedef struct {
    const char *name;
    uint32_t started_us;
    uint32_t count;
    uint32_t sum_us;
    uint32_t max_us;
    bool running;
} profiling_stopwatch_t;

static profiling_stopwatch_t stopwatches[PROFILING_MAX_STOPWATCHES];

void profiling_stopwatch_init(uint32_t id, const char *name) {
    if (id < PROFILING_MAX_STOPWATCHES) {
        stopwatches[id] = (profiling_stopwatch_t){ .name = name };
    }
}

void profiling_start(uint32_t id) {
    if (id < PROFILING_MAX_STOPWATCHES && stopwatches[id].name != NULL) {
        stopwatches[id].started_us = time_us_32();
        stopwatches[id].running = true;
    }
}

void profiling_stop(uint32_t id) {
    if (id >= PROFILING_MAX_STOPWATCHES || !stopwatches[id].running) {
        return;
    }

    profiling_stopwatch_t *stopwatch = &stopwatches[id];
    uint32_t elapsed_us = time_us_32() - stopwatch->started_us;
    stopwatch->running = false;
    ++stopwatch->count;
    stopwatch->sum_us += elapsed_us;
    if (elapsed_us > stopwatch->max_us) {
        stopwatch->max_us = elapsed_us;
    }
}

bool profiling_get(uint32_t id, profiling_result_t *result) {
    if (id >= PROFILING_MAX_STOPWATCHES || stopwatches[id].name == NULL) {
        return false;
    }

    const profiling_stopwatch_t *stopwatch = &stopwatches[id];
    result->name = stopwatch->name;
    result->count = stopwatch->count;
    result->mean_us = stopwatch->count == 0 ? 0.0 : (double)stopwatch->sum_us / stopwatch->count;
    result->max_us = stopwatch->max_us;
    return true;
}

void profiling_reset(void) {
    // Текущие замеры начались до сброса и в новую статистику не попадут.
    for (uint32_t id = 0; id < PROFILING_MAX_STOPWATCHES; ++id) {
        stopwatches[id] = (profiling_stopwatch_t){ .name = stopwatches[id].name };
    }
}
#endif
