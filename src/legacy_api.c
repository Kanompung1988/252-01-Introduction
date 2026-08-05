#include "api_bridge_lab.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int legacy_parse_year(const char *record) {
    const char *colon;

    if (record == NULL) {
        return 0;
    }

    colon = strchr(record, ':');
    if (colon == NULL) {
        return 0;
    }

    return atoi(colon + 1);
}

void legacy_make_slug(const char *name, char *out) {
    size_t i;

    if (name == NULL || out == NULL) {
        return;
    }

    for (i = 0; name[i] != '\0'; i++) {
        char c = name[i];
        if (c == ' ') {
            out[i] = '_';
        } else {
            out[i] = (char)tolower((unsigned char)c);
        }
    }
    out[i] = '\0';
}

