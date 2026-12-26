#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "platform.h"
#include "secret.h"

static void read_line(char *buf, size_t max_len) {
    if (!fgets(buf, (int)max_len, stdin)) {
        exit(1);
    }
    buf[strcspn(buf, "\r\n")] = '\0';
}

int main(void) {
    static char command[CMD_BUF_LEN];
    static char data[SECRET_BUF_LEN];

    platform_init();
    platform_led(false, true, false);

    while (1) {

        // Read command
        secure_wipe(command, sizeof(command));
        secure_wipe(data, sizeof(data));
        read_line(command, sizeof(command));

        // Handle HELLO
        if (strcmp(command, "HELLO") == 0) {
            printf("picotp\n");
            continue;
        }

        // Handle SET
        if (strcmp(command, "SET") == 0) {
            platform_led(false, false, true);
            read_line(data, sizeof(data));
            secret_set(data);
            platform_led(true, false, false);
            platform_schedule_reboot(SECRET_TIMEOUT);
            printf("Secret (%lu bytes) is set.\n\n", strlen(data));
            continue;
        }

        // Handle GET
        if (strcmp(command, "GET") == 0) {
            secret_get(data);
            printf("%s\n", data);
            platform_led(true, true, true);
            platform_schedule_reboot(REBOOT_TIMEOUT);
            continue;
        }

        // Handle REBOOT
        if (strcmp(command, "REBOOT") == 0) {
            printf("Rebooting.\n");
            platform_led(false, false, false);
            platform_schedule_reboot(REBOOT_TIMEOUT);
            continue;
        }

    }
}
