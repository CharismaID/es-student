#pragma once

#include <stdbool.h>
#include <stdint.h>

uint64_t systime_us(void);
uint64_t systime_ms(void);

// Следующее срабатывание отсчитывается от прошлого срабатывания, а не от
// «сейчас»: моменты лежат на неподвижной сетке 0, P, 2P, 3P и так далее.
// Если задача отстала больше чем на период, пропущенные срабатывания не
// догоняются, а отсчёт начинают заново от текущего момента.
bool systime_period_elapsed(uint64_t *last_us, uint64_t period_us);
