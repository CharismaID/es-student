#include "platform/platform.h"
#include "logic/logic.h"

/* TODO(4.2): прошивка не собирается без шаблона модуля 2.
   Подключите заголовки из 231-firmware-template и libs/stdio-text-protocol,
   которые дают stdio_text_protocol_handle() и api_handle(). См. п4.2.1 шаг 2
   и п4.1.1 шаг 4 учебника. Пока их нет, суперцикл ниже помечен TODO. */

int main(void)
{
    platform_init();

    for (;;)
    {
        /* TODO: stdio_text_protocol_handle(); */
        /* TODO: api_handle(); */
        logic_handle();
    }
}