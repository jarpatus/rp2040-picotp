#include "secret.h"
#include <stdio.h>
#include <string.h>

static char g_secret_buf[SECRET_BUF_LEN];

void secure_wipe(void *buf, size_t len) {
    volatile unsigned char *p = (volatile unsigned char *)buf;
    while (len--) *p++ = 0;
}

void secret_set(const char *data) {
    secure_wipe(g_secret_buf, sizeof(g_secret_buf));
    snprintf(g_secret_buf, sizeof(g_secret_buf), "%s", data);
}

void secret_get(char *out) {
    snprintf(out, SECRET_BUF_LEN, "%s", g_secret_buf);
    secure_wipe(g_secret_buf, sizeof(g_secret_buf));
}
