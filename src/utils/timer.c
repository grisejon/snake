#define _POSIX_C_SOURCE 199309L
#include "timer.h"
#include <time.h>

#ifdef _WIN32
#include <windows.h>
uint64_t timer_now_ms(void) { return GetTickCount64(); }
void timer_sleep_ms(uint32_t ms) { Sleep(ms); }
#else
uint64_t timer_now_ms(void) {
    struct timespec ts; 
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ((uint64_t)ts.tv_sec * 1000) + ((uint64_t)ts.tv_nsec / 1000000);
}
void timer_sleep_ms(uint32_t ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000 };
    nanosleep(&ts, NULL);
}
#endif
