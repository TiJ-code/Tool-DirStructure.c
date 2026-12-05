#pragma once

#include <stdbool.h>
#include <stddef.h>

bool read_word(char *buffer, size_t buffer_size);

bool read_modules(
    char modules[][256],
    size_t module_capacity,
    size_t *module_count
);