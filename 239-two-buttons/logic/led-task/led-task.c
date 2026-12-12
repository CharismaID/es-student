#include "led-task/led-task.h"

#include "platform/platform.h"
#include "systime/systime.h"

// Начальное состояние после сброса — «мигает» с периодом 1000 мс (Ф3.1)
static const uint32_t LED_DEFAULT_PERIOD_MS = 1000;

static led_state_t led_state;
static uint32_t period_ms;
static uint64_t half_period_us;
static uint64_t last_toggle_us;
static bool led_lit;

static void led_set(bool on)
{
    led_lit = on;
    platform_led_set(on);
}

void led_task_init(void)
{
    led_task_set_period_ms(LED_DEFAULT_PERIOD_MS);
    led_task_set_state(LED_STATE_BLINK);
}

void led_task_set_state(led_state_t state)
{
    led_state = state;

    // Действие при входе: выполняется один раз, в момент перехода
    switch (state)
    {
    case LED_STATE_OFF:
        led_set(false);
        break;
    case LED_STATE_ON:
        led_set(true);
        break;
    case LED_STATE_BLINK:
        // Первое переключение — на ближайшей итерации: метка указывает в прошлое
        last_toggle_us = 0;
        break;
    }
}

led_state_t led_task_get_state(void)
{
    return led_state;
}

bool led_task_set_period_ms(uint32_t new_period_ms)
{
    // С нулевым полупериодом светодиод переключался бы
    // на каждой итерации: такой период не принимается
    if (new_period_ms == 0)
    {
        return false;
    }

    period_ms = new_period_ms;
    half_period_us = (uint64_t)new_period_ms * 1000 / 2;
    return true;
}

uint32_t led_task_get_period_ms(void)
{
    return period_ms;
}

void led_task_next_state(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:
        led_task_set_state(LED_STATE_ON);
        break;
    case LED_STATE_ON:
        led_task_set_state(LED_STATE_BLINK);
        break;
    case LED_STATE_BLINK:
        led_task_set_state(LED_STATE_OFF);
        break;
    }
}

void led_task_next_period(void)
{
    // круг периодов второй кнопки
    static const uint32_t periods_ms[] = {250, 500, 1000};
    const uint32_t count = sizeof periods_ms / sizeof periods_ms[0];
    uint32_t next = periods_ms[0];

    for (uint32_t i = 0; i < count; i++)
    {
        if (period_ms == periods_ms[i])
        {
            next = periods_ms[(i + 1) % count];
            break;
        }
    }

    led_task_set_period_ms(next);
}

void led_task_blink(void)
{
    led_task_set_state(LED_STATE_BLINK);
}

void led_task_handle(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:
    case LED_STATE_ON:
        // Светодиод установлен при входе в состояние, делать нечего
        break;
    case LED_STATE_BLINK:
        if (systime_period_elapsed(&last_toggle_us, half_period_us))
        {
            led_set(!led_lit);
        }
        break;
    }
}
