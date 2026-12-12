#pragma once

#include <stdbool.h>
#include <stdint.h>

// Число членов ряда по умолчанию (Ф5.1)
#define PI_TASK_DEFAULT_TERMS 1000000

typedef enum {
    PI_STATE_NOT_STARTED,
    PI_STATE_RUNNING,
    PI_STATE_DONE,
} pi_state_t;

// false — расчёт уже идёт (Ф5.4)
bool pi_task_start(uint32_t terms);
void pi_task_handle(void);

// Возвращает состояние расчёта; когда готово — записывает значение и время
pi_state_t pi_task_get_result(double *pi, uint32_t *time_ms);
