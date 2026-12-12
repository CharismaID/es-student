#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    LED_STATE_OFF,
    LED_STATE_ON,
    LED_STATE_BLINK,
} led_state_t;

void led_task_init(void);

// Переход в состояние выполняется только через эту функцию:
// действие при входе выполняется один раз, в момент перехода.
void led_task_set_state(led_state_t state);
led_state_t led_task_get_state(void);

// Нулевой период не принимается
bool led_task_set_period_ms(uint32_t period_ms);
uint32_t led_task_get_period_ms(void);

// Следующее состояние по кругу «выключен» → «горит» → «мигает» → «выключен»
void led_task_next_state(void);

// Следующий период по кругу 250 → 500 → 1000 мс
void led_task_next_period(void);

// Перевод светодиода в состояние «мигает»
void led_task_blink(void);

void led_task_handle(void);
