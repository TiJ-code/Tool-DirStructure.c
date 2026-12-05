#include "input.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define END_WORD "#END"

bool read_word(char *buffer, const size_t buffer_size) {
    if (fgets(buffer, (int32_t) buffer_size, stdin) == NULL) {
        return false;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer[0] != '\0';
}

bool read_modules(
    char modules[][256],
    const size_t module_capacity,
    size_t *module_count
) {
    *module_count = 0;

    while (*module_count < module_capacity) {
        printf("> ");

        char input[256];

        if (!read_word(input, sizeof(input))) {
            return false;
        }

        if (strcmp(input, END_WORD) == 0) {
            return true;
        }

        snprintf(
            modules[*module_count],
            sizeof(modules[*module_count]),
            "%s",
            input
        );

        (*module_count)++;
    }

    return true;
}