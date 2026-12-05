#pragma once

#include <stdbool.h>
#include <stddef.h>

bool replace_token(
    char *destination,
    size_t destination_size,
    const char *source,
    const char *token,
    const char *replacement
);

bool resolve_path(
    char *output,
    size_t output_size,
    const char *pattern,
    const char *root,
    const char *module
);

bool validate_path_pattern(const char *pattern);

bool join_path(
    char *output,
    size_t output_size,
    const char *parent,
    const char *child
);
