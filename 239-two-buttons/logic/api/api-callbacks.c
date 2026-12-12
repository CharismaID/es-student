#include "api/api-commands.h"

#include "button-task/button-task.h"
#include "device/device.h"
#include "firmware.h"
#include "led-task/led-task.h"
#include "pi-task/pi-task.h"
#include "platform/platform.h"
#include "profiling/profiling.h"
#include "systime/systime.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Число без знака из десятичной записи. false — в записи не только цифры
// или число не помещается в uint32_t.
static bool parse_u32(const char *text, uint32_t *value)
{
    // strtoul приняла бы и знак: из "-1" получилось бы 4294967295
    if (!isdigit((unsigned char)text[0]))
    {
        return false;
    }

    char *end;
    errno = 0;
    unsigned long number = strtoul(text, &end, 10);

    // после числа остались символы или число не поместилось
    if (*end != '\0' || errno == ERANGE || number > UINT32_MAX)
    {
        return false;
    }

    *value = (uint32_t)number;
    return true;
}

static void print_led(led_state_t state)
{
    static const char *const names[] = {
        [LED_STATE_OFF] = "off",
        [LED_STATE_ON] = "on",
        [LED_STATE_BLINK] = "blink",
    };

    printf("led: %s, period %u ms\n", names[state], (unsigned)led_task_get_period_ms());
}

static void cmd_info(const command_t *command)
{
    device_info_t info;
    device_get_info(&info);

    printf("name: %s\n", FIRMWARE_NAME);
    printf("version: %s\n", FIRMWARE_VERSION);
    printf("project: %s\n", FIRMWARE_PROJECT);
    printf("repo: %s\n", FIRMWARE_REPO);
    printf("board: %s\n", info.board);
    printf("serial: %s\n", info.serial);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n",
           (unsigned)info.manufacturer, (unsigned)info.part, (unsigned)info.revision);
    printf("pico-sdk: %s\n", info.sdk_version);
}

static void cmd_uptime(const command_t *command)
{
    printf("uptime: %llu ms\n", (unsigned long long)systime_ms());
}

static void cmd_led_enable(const command_t *command)
{
    led_task_set_state(LED_STATE_ON);
    print_led(LED_STATE_ON);
}

static void cmd_led_disable(const command_t *command)
{
    led_task_set_state(LED_STATE_OFF);
    print_led(LED_STATE_OFF);
}

static void cmd_led_blink(const command_t *command)
{
    led_task_set_state(LED_STATE_BLINK);
    print_led(LED_STATE_BLINK);
}

static void cmd_led_period(const command_t *command)
{
    uint32_t period_ms;

    if (command->argc != 1 || !parse_u32(command->argv[0], &period_ms))
    {
        puts("error: usage led_period <period_ms>");
        return;
    }

    if (!led_task_set_period_ms(period_ms))
    {
        puts("error: period_ms must be greater than 0");
        return;
    }

    print_led(led_task_get_state());
}

static void cmd_button(const command_t *command)
{
    for (uint32_t b = 0; b < PLATFORM_BUTTON_COUNT; b++)
    {
        printf("button %u: %s, presses %u\n", (unsigned)b + 1,
               button_task_is_pressed((platform_button_t)b) ? "pressed" : "released",
               (unsigned)button_task_get_press_count((platform_button_t)b));
    }
}

static void cmd_pi_start(const command_t *command)
{
    uint32_t terms = PI_TASK_DEFAULT_TERMS;

    if (command->argc > 1 ||
        (command->argc == 1 && !parse_u32(command->argv[0], &terms)))
    {
        puts("error: usage pi_start [<terms>]");
        return;
    }

    if (terms == 0)
    {
        puts("error: terms must be greater than 0");
        return;
    }

    if (!pi_task_start(terms))
    {
        puts("error: pi is busy");
        return;
    }

    printf("pi: started, %u terms\n", (unsigned)terms);
}

static void cmd_pi(const command_t *command)
{
    double pi = 0.0;
    uint32_t time_ms = 0;

    switch (pi_task_get_result(&pi, &time_ms))
    {
    case PI_STATE_NOT_STARTED:
        puts("pi: not started");
        break;
    case PI_STATE_RUNNING:
        puts("pi: running");
        break;
    case PI_STATE_DONE:
        printf("pi: %.9f in %u ms\n", pi, (unsigned)time_ms);
        break;
    }
}

static void cmd_profiling(const command_t *command)
{
#if PROFILING_ENABLED
    profiling_result_t result;

    for (uint32_t id = 0; id < PROFILING_STOPWATCH_COUNT; id++)
    {
        if (profiling_get(id, &result))
        {
            printf("%-10s count %u    mean %.2f us  max %u us\n",
                   result.name, (unsigned)result.count,
                   result.mean_us, (unsigned)result.max_us);
        }
    }
#else
    puts("profiling is disabled in this build");
#endif
}

static void cmd_profiling_reset(const command_t *command)
{
    profiling_reset();
    puts("profiling reset");
}

const api_command_t api_commands[] = {
    {"info", "device passport", cmd_info},
    {"uptime", "time since reset", cmd_uptime},
    {"led_enable", "led on", cmd_led_enable},
    {"led_disable", "led off", cmd_led_disable},
    {"led_blink", "led blink", cmd_led_blink},
    {"led_period", "blink period: led_period <period_ms>", cmd_led_period},
    {"button", "buttons state and presses", cmd_button},
    {"pi_start", "start pi calculation: pi_start [<terms>]", cmd_pi_start},
    {"pi", "pi result or state", cmd_pi},
    {"profiling", "stopwatch results", cmd_profiling},
    {"profiling_reset", "reset stopwatch results", cmd_profiling_reset},
};

const uint32_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);
