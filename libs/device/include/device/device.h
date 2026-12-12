#pragma once

#include <stdint.h>

// Сведения о плате и кристалле. Паспорт печатает обработчик команды —
// модуль только возвращает данные.
typedef struct
{
    const char *board;
    char serial[17];
    uint32_t manufacturer;
    uint32_t part;
    uint32_t revision;
    const char *sdk_version;
} device_info_t;

void device_get_info(device_info_t *info);
