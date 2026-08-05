#include "api_bridge_lab.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

int modern_parse_year(const char *record, int *out_year) {
    const char *colon;
    const char *val_str;
    char *endptr;
    long val;

    if (record == NULL || out_year == NULL) {
        return -1;
    }

    colon = strchr(record, ':');
    if (colon == NULL) {
        return -1;
    }

    val_str = colon + 1;
    if (*val_str == '\0' || *val_str == '\r' || *val_str == '\n') {
        return -1;
    }

    errno = 0;
    val = strtol(val_str, &endptr, 10);

    if (errno != 0 || endptr == val_str) {
        return -1;
    }

    if (*endptr == '\r') {
        endptr++;
    }
    if (*endptr == '\n') {
        endptr++;
    }

    if (*endptr != '\0') {
        return -1;
    }

    if (val < INT_MIN || val > INT_MAX) {
        return -1;
    }

    *out_year = (int)val;
    return 0;
}

int modern_make_slug(const char *name, char *out, size_t out_size) {
    size_t i;

    if (name == NULL || out == NULL || out_size == 0) {
        return -1;
    }

    for (i = 0; name[i] != '\0' && i + 1 < out_size; i++) {
        char c = name[i];
        if (c == ' ') {
            out[i] = '_';
        } else {
            out[i] = (char)tolower((unsigned char)c);
        }
    }

    if (name[i] != '\0') {
        return -1;
    }

    out[i] = '\0';
    return 0;
}

