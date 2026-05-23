#ifndef TIMER_H
#define TIMER_H
#include <stdint.h>
uint64_t timer_now_ms(void);
void timer_sleep_ms(uint32_t ms);
#endif
