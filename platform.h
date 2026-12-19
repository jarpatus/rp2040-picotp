#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdbool.h>
#include <stdint.h>

void platform_init(void);
void platform_led(bool r, bool g, bool b);
void platform_schedule_reboot(uint32_t delay_ms);
void platform_cancel_reboot(void);

#endif
