#include "pi-task/pi-task.h"

#include "systime/systime.h"

// 585 тактов на член при 125 МГц дают около 4,7 мкс.
// 80 членов занимают около 375 мкс, оставляя запас до 500 мкс.
#define PI_TERMS_PER_CALL 80

static pi_state_t pi_state = PI_STATE_NOT_STARTED;
static uint32_t pi_k;
static uint32_t pi_terms;
static double pi_sum;
static double pi_sign;
static double pi_result;
static uint64_t pi_started_us;
static uint64_t pi_finished_us;

bool pi_task_start(uint32_t terms) {
    if (pi_state == PI_STATE_RUNNING || terms == 0) {
        return false;
    }

    pi_k = 0;
    pi_terms = terms;
    pi_sum = 0.0;
    pi_sign = (terms & 1u) ? 1.0 : -1.0;
    pi_started_us = systime_us();
    pi_state = PI_STATE_RUNNING;
    return true;
}

void pi_task_handle(void) {
    if (pi_state != PI_STATE_RUNNING) {
        return;
    }

    // Ограничиваем порцию до сложения, чтобы конец не переполнил uint32_t.
    uint32_t remaining = pi_terms - pi_k;
    uint32_t count = remaining < PI_TERMS_PER_CALL ? remaining : PI_TERMS_PER_CALL;
    uint32_t end = pi_k + count;

    // Складываем от меньших по модулю членов к большим, уменьшая ошибку округления.
    for (; pi_k < end; ++pi_k) {
        uint32_t index = pi_terms - 1 - pi_k;
        pi_sum += pi_sign / (2.0 * index + 1.0);
        pi_sign = -pi_sign;
    }

    if (pi_k == pi_terms) {
        pi_result = 4.0 * pi_sum;
        pi_finished_us = systime_us();
        pi_state = PI_STATE_DONE;
    }
}

pi_state_t pi_task_get_state(void) {
    return pi_state;
}

bool pi_task_get_result(double *result, uint64_t *elapsed_us) {
    if (pi_state != PI_STATE_DONE) {
        return false;
    }

    *result = pi_result;
    *elapsed_us = pi_finished_us - pi_started_us;
    return true;
}
