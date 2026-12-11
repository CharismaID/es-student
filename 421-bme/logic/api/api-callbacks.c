/* TODO(4.2): файл не собирается без зависимостей модуля 2 и 4.1.
   - Скопируйте api.h, api.c и api-commands.h из 231-firmware-template/logic/api
     (они дают command_t и api_command_t).
   - Скопируйте libs/stdio-text-protocol из модуля 2.
   - Скопируйте hex_digit() и read_byte() из 411-i2c-spi (п4.1.1, шаг 4).
   Разбор аргументов команд ниже помечен TODO: он использует read_byte() /
   read_decimal() и структуру command_t из шаблона. */

#include "api/api-commands.h"
#include "bme280-driver.h"
#include "platform/platform.h"
#include "logic/logic.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static platform_bme_bus_t bus = {.address = 0x76};
static bme280_t sensor = {
    .interface = &bus,
    .read = platform_bme_read,
    .write = platform_bme_write,
    .time_us = platform_time_us,
    .log = platform_bme_log,
};

/* Состояние телеметрии (п4.2.4). */
static uint32_t period_ms;
static uint64_t next_poll_us;
static bool telemetry_needs_init = true;

static bool read_decimal(const char *text, uint32_t max, uint32_t *value)
{
    if (*text == '+' || *text == '-')
        return false;

    char *end;
    errno = 0;
    unsigned long result = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE || result > max)
        return false;

    *value = (uint32_t)result;
    return true;
}

static const char *status_name(bme280_status_t status)
{
    static const char *const names[] = {
        [BME280_OK] = "BME280_OK",
        [BME280_BAD_ARGUMENT] = "BME280_BAD_ARGUMENT",
        [BME280_IO_ERROR] = "BME280_IO_ERROR",
        [BME280_WRONG_DEVICE] = "BME280_WRONG_DEVICE",
        [BME280_TIMEOUT] = "BME280_TIMEOUT",
        [BME280_UNIMPLEMENTED] = "BME280_UNIMPLEMENTED",
        [BME280_NOT_INITIALIZED] = "BME280_NOT_INITIALIZED",
    };
    return names[status];
}

static void print_sample(bme280_status_t status, const bme280_sample_t *sample)
{
    printf("%s", status_name(status));
    if (status == BME280_OK)
    {
        int32_t t = sample->temperature_centi_c;
        uint32_t magnitude = (uint32_t)(t < 0 ? -(int64_t)t : t);
        uint32_t h = sample->humidity_milli_pct;

        printf(" %s%" PRIu32 ".%02" PRIu32 " °C, %" PRIu32
               " Pa, %" PRIu32 ".%03" PRIu32 " %%RH",
               t < 0 ? "-" : "", magnitude / 100, magnitude % 100,
               sample->pressure_pa, h / 1000, h % 1000);
    }

    puts("");
}

static void bme_init(const command_t *command)
{
    /* TODO(4.2): разбор аргументов через command + read_byte():
       - без аргументов оставить bus.address;
       - один аргумент — принять только 0x76 или 0x77, сохранить в bus.address;
       - иначе напечатать BME280_BAD_ARGUMENT и выйти. */
    (void)command;

    bme280_status_t status = bme280_init(&sensor);
    telemetry_needs_init = status != BME280_OK;
    printf("%s\n", status_name(status));
}

static void bme_id(const command_t *command)
{
    /* TODO(4.2): если есть аргументы — напечатать BME280_BAD_ARGUMENT. */
    (void)command;
    printf("%s\n", status_name(bme280_check_id(&sensor)));
}

static void read_regs(const command_t *command)
{
    /* TODO(4.2): reg через read_byte(), length через read_decimal()
       с пределом 256 - reg; нулевой length не принимать. */
    (void)command;
    uint8_t reg = 0;
    uint32_t length = 0;
    uint8_t buffer[256];

    bme280_status_t status = bme280_read_reg(&sensor, reg, buffer, length);
    printf("%s", status_name(status));
    if (status == BME280_OK)
        for (uint32_t i = 0; i < length; i++)
            printf(" 0x%02X", buffer[i]);
    puts("");
}

static void write_reg(const command_t *command)
{
    /* TODO(4.2): принять ровно два аргумента — reg и value через read_byte(). */
    (void)command;
    uint8_t reg = 0;
    uint8_t value = 0;
    printf("%s\n", status_name(bme280_write_reg(&sensor, reg, value)));
}

static void bme_raw(const command_t *command)
{
    /* TODO(4.2): если есть аргументы — BME280_BAD_ARGUMENT. */
    (void)command;
    bme280_raw_t raw;
    bme280_status_t status = bme280_measure_raw(&sensor, &raw);
    printf("%s", status_name(status));
    if (status == BME280_OK)
        printf(" %" PRIu32 " %" PRIu32 " %" PRIu16,
               raw.temperature, raw.pressure, raw.humidity);
    puts("");
}

static void measure(const command_t *command)
{
    /* TODO(4.2): если есть аргументы — BME280_BAD_ARGUMENT. */
    (void)command;
    bme280_sample_t sample;
    bme280_status_t status = bme280_measure(&sensor, &sample);
    print_sample(status, &sample);
}

static void bme_tm(const command_t *command)
{
    /* TODO(4.2): разобрать один аргумент через read_decimal() с пределом
       UINT32_MAX; при ошибке напечатать BME280_BAD_ARGUMENT и оставить период. */
    (void)command;
    uint32_t requested = 0;

    period_ms = requested;
    next_poll_us = platform_time_us(NULL) + (uint64_t)period_ms * 1000;
    puts("BME280_OK");
}

void logic_handle(void)
{
    if (period_ms == 0)
        return;

    uint64_t now = platform_time_us(NULL);
    if (now < next_poll_us)
        return;

    next_poll_us = now + (uint64_t)period_ms * 1000;

    bme280_status_t status = BME280_OK;
    if (telemetry_needs_init)
        status = bme280_init(&sensor);

    bme280_sample_t sample;
    if (status == BME280_OK)
        status = bme280_measure(&sensor, &sample);

    telemetry_needs_init = status != BME280_OK;
    printf("TM ");
    print_sample(status, &sample);
}

const api_command_t api_commands[] = {
    {"bme_init", "[address]", bme_init},
    {"bme_id", "check chip ID", bme_id},
    {"read_regs", "<register> <count>", read_regs},
    {"write_reg", "<register> <value>", write_reg},
    {"bme_raw", "raw T, P and H", bme_raw},
    {"measure", "T, P and H", measure},
    {"bme_tm", "<period_ms>", bme_tm},
};