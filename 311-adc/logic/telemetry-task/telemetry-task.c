#include "telemetry-task/telemetry-task.h"

#include <stddef.h>

#include "platform/platform.h"
#include "systime/systime.h"

#define TELEMETRY_MIN_PERIOD_MS 10

static telemetry_state_t telemetry_state;
static telemetry_task_callback_t record_callback;
static uint64_t period_us;
static uint64_t last_sample_us;

void telemetry_task_init(telemetry_task_callback_t on_record) {
    record_callback = on_record;
    telemetry_state = TELEMETRY_STATE_IDLE;
    period_us = 0;
}

void telemetry_task_handle(void) {
    switch (telemetry_state) {
    case TELEMETRY_STATE_IDLE:
        return;
    case TELEMETRY_STATE_RUN:
        if (!systime_period_elapsed(&last_sample_us, period_us) || record_callback == NULL) {
            return;
        }

        telemetry_record_t record;
        record.time_us = systime_us();
        record.voltage_v = platform_voltage_read();
        record.temp_c = platform_temp_read();
        record_callback(&record);
        break;
    }
}

bool telemetry_task_start(uint32_t period_ms) {
    if (period_ms < TELEMETRY_MIN_PERIOD_MS) {
        return false;
    }

    period_us = (uint64_t)period_ms * 1000;
    // Беззнаковое вычитание позволяет снять первый отсчёт сразу после запуска.
    last_sample_us = systime_us() - period_us;
    telemetry_state = TELEMETRY_STATE_RUN;
    return true;
}

void telemetry_task_stop(void) {
    telemetry_state = TELEMETRY_STATE_IDLE;
}

telemetry_state_t telemetry_task_get_state(void) {
    return telemetry_state;
}

uint32_t telemetry_task_get_period_ms(void) {
    return (uint32_t)(period_us / 1000);
}
