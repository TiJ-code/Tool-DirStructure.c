#pragma once

#include <stdbool.h>
#include <stddef.h>

bool create_structure_from_template(
    const char *template_path,
    const char *root,
    char modules[][256],
    size_t module_count
);
