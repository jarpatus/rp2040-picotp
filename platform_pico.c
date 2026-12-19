#include <stdbool.h>
#include <stdio.h>
#include "config.h"
#include "hardware/watchdog.h"
#include "pico/stdlib.h"
#include "pico/time.h"
#include "platform.h"

static alarm_id_t g_reboot_alarm = 0;

static int64_t platform_reboot(alarm_id_t id, void *user_data) {
    watchdog_reboot(0, 0, 50);
    return 0;
}

void platform_init(void) {
    stdio_init_all();
    setvbuf(stdout, NULL, _IONBF, 0);
    gpio_init(LED_R_PIN);
    gpio_init(LED_G_PIN);
    gpio_init(LED_B_PIN);
    gpio_set_dir(LED_R_PIN, GPIO_OUT);
    gpio_set_dir(LED_G_PIN, GPIO_OUT);
    gpio_set_dir(LED_B_PIN, GPIO_OUT);
}

void platform_led(bool r, bool g, bool b) {
    gpio_put(LED_R_PIN, r ^ LED_ACTIVE_LOW);
    gpio_put(LED_G_PIN, g ^ LED_ACTIVE_LOW);
    gpio_put(LED_B_PIN, b ^ LED_ACTIVE_LOW);
}

void platform_schedule_reboot(uint32_t delay_ms) {
    platform_cancel_reboot();
    g_reboot_alarm = add_alarm_in_ms(delay_ms, platform_reboot, NULL, true);
}

void platform_cancel_reboot(void) {
    cancel_alarm(g_reboot_alarm);
    g_reboot_alarm = 0;
}
