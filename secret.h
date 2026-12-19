#include <stddef.h>
#include "config.h"

void secure_wipe(void *buf, size_t len);
void secret_set(const char *data);
void secret_get(char *out);
