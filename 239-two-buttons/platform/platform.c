#include "platform/platform.h"

#include "hardware/gpio.h"
#include "pico/stdlib.h"

enum
{
    PLATFORM_LED_PIN = PICO_DEFAULT_LED_PIN,
};

// первая кнопка (состояние светодиода) — GP15,
// вторая кнопка (период мигания) — GP14, физический вывод 19
static const uint button_pins[PLATFORM_BUTTON_COUNT] = {15, 14};

void platform_init(void)
{
    stdio_init_all();

    gpio_init(PLATFORM_LED_PIN);
    gpio_set_dir(PLATFORM_LED_PIN, GPIO_OUT);

    // кнопки замыкают вывод на землю, выводы подтянуты к питанию
    for (uint b = 0; b < PLATFORM_BUTTON_COUNT; b++)
    {
        gpio_init(button_pins[b]);
        gpio_set_dir(button_pins[b], GPIO_IN);
        gpio_pull_up(button_pins[b]);
    }
}

void platform_led_set(bool on)
{
    gpio_put(PLATFORM_LED_PIN, on);
}

bool platform_button_read(platform_button_t button)
{
    // нажатая кнопка даёт на выводе ноль
    return !gpio_get(button_pins[button]);
}
