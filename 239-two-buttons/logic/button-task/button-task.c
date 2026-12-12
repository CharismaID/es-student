#include "button-task/button-task.h"

#include "platform/platform.h"
#include "systime/systime.h"

#include <stddef.h>

// новый уровень принимается, только если продержался эту длительность: 20 мс
static const uint64_t DEBOUNCE_US = 20000;

// порог долгого нажатия: 1 с
static const uint64_t LONG_PRESS_US = 1000000;

typedef enum {
    BUTTON_RELEASED,
    BUTTON_PRESSING,
    BUTTON_PRESSED,
    BUTTON_RELEASING,
} button_state_t;

// машина состояний каждой кнопки своя: кнопки адресуются номером
typedef struct {
    button_state_t state;
    uint64_t change_us;
    uint64_t press_us;
    uint32_t presses;
    bool long_reported;
    button_task_callback_t on_press;
    button_task_callback_t on_long_press;
} button_t;

static button_t buttons[PLATFORM_BUTTON_COUNT];

void button_task_init(platform_button_t button, button_task_callback_t on_press,
                      button_task_callback_t on_long_press)
{
    if (button >= PLATFORM_BUTTON_COUNT)
        return;

    buttons[button].state = BUTTON_RELEASED;
    buttons[button].presses = 0;
    buttons[button].long_reported = false;
    buttons[button].on_press = on_press;
    buttons[button].on_long_press = on_long_press;
}

void button_task_handle(void)
{
    uint64_t now_us = systime_us();

    for (uint32_t b = 0; b < PLATFORM_BUTTON_COUNT; b++)
    {
        button_t *button = &buttons[b];
        bool pressed = platform_button_read((platform_button_t)b);

        switch (button->state)
        {
        case BUTTON_RELEASED:
            if (pressed)
            {
                button->change_us = now_us;
                button->state = BUTTON_PRESSING;
            }
            break;
        case BUTTON_PRESSING:
            if (!pressed)
            {
                button->state = BUTTON_RELEASED;
            }
            else if (now_us - button->change_us >= DEBOUNCE_US)
            {
                button->press_us = now_us;
                button->long_reported = false;
                button->presses++;
                button->state = BUTTON_PRESSED;

                // кнопка без долгого действия сообщает о нажатии сразу
                if (button->on_long_press == NULL && button->on_press != NULL)
                {
                    button->on_press();
                }
            }
            break;
        case BUTTON_PRESSED:
            if (!pressed)
            {
                button->change_us = now_us;
                button->state = BUTTON_RELEASING;
            }
            else if (button->on_long_press != NULL && !button->long_reported &&
                     now_us - button->press_us >= LONG_PRESS_US)
            {
                // долгое нажатие сообщается один раз, сколько ни держи кнопку
                button->long_reported = true;
                button->on_long_press();
            }
            break;
        case BUTTON_RELEASING:
            if (pressed)
            {
                button->state = BUTTON_PRESSED;
            }
            else if (now_us - button->change_us >= DEBOUNCE_US)
            {
                button->state = BUTTON_RELEASED;

                // короткое нажатие сообщается при отпускании,
                // если долгое не сработало
                if (button->on_long_press != NULL && !button->long_reported &&
                    button->on_press != NULL)
                {
                    button->on_press();
                }
            }
            break;
        }
    }
}

bool button_task_is_pressed(platform_button_t button)
{
    if (button >= PLATFORM_BUTTON_COUNT)
        return false;

    // Кнопка нажата и в состоянии «нажата», и в «отпускание?»:
    // пока отпускание не подтвердилось, её считают нажатой
    return buttons[button].state == BUTTON_PRESSED ||
           buttons[button].state == BUTTON_RELEASING;
}

uint32_t button_task_get_press_count(platform_button_t button)
{
    if (button >= PLATFORM_BUTTON_COUNT)
        return 0;

    return buttons[button].presses;
}
