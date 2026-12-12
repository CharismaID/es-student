#include "pi-task/pi-task.h"

#include "systime/systime.h"

#include <stddef.h>

// прикидка: член ряда стоит около 585 тактов ≈ 4,7 мкс при 125 МГц;
// порция из 100 членов — около 0,5 мс, обработчик укладывается в 1 мс (Н1)
#define PI_TERMS_PER_CALL 100

static pi_state_t pi_state;
static uint32_t pi_k;
static uint32_t pi_n;
static double pi_sum;
static double pi_sign;
static double pi_result;
static uint64_t pi_start_us;
static uint64_t pi_end_us;

bool pi_task_start(uint32_t terms)
{
    if (pi_state == PI_STATE_RUNNING)
    {
        return false;
    }

    pi_n = terms;
    pi_k = 0;
    pi_sum = 0.0;
    pi_sign = 1.0;
    pi_start_us = systime_us();
    pi_state = PI_STATE_RUNNING;
    return true;
}

void pi_task_handle(void)
{
    if (pi_state != PI_STATE_RUNNING)
    {
        return;
    }

    // Очередная порция членов ряда, но не дальше последнего
    uint32_t end = pi_k + PI_TERMS_PER_CALL;
    if (end < pi_k || end > pi_n)
    {
        // Возле UINT32_MAX сумма не помещается в 32 бита:
        // концом порции становится последний член
        end = pi_n;
    }

    for (; pi_k < end; pi_k++)
    {
        pi_sum += pi_sign / (2.0 * pi_k + 1.0);
        pi_sign = -pi_sign;
    }

    if (pi_k == pi_n)
    {
        pi_result = 4.0 * pi_sum;
        pi_end_us = systime_us();
        pi_state = PI_STATE_DONE;
    }
}

pi_state_t pi_task_get_result(double *pi, uint32_t *time_ms)
{
    if (pi_state == PI_STATE_DONE)
    {
        if (pi != NULL)
        {
            *pi = pi_result;
        }
        if (time_ms != NULL)
        {
            *time_ms = (uint32_t)((pi_end_us - pi_start_us) / 1000);
        }
    }

    return pi_state;
}
