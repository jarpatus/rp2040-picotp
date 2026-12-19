#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "platform.h"

static void platform_reboot(int sig) {
    (void)sig;
    exit(0);
}

void platform_init(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    signal(SIGALRM, platform_reboot);
}

void platform_led(bool r, bool g, bool b) {
    printf("LED: %d %d %d\n", r, g, b);
}

void platform_cancel_reboot(void) {
    alarm(0);
}

void platform_schedule_reboot(uint32_t delay_ms) {
    unsigned int seconds = delay_ms / 1000;
    alarm(seconds > 0 ? seconds : 1);
}

