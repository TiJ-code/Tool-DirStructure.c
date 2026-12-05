#pragma once

#include <stdbool.h>

#include "project.h"

bool create_structure_from_template(
    const char *template_path,
    const Project *project
);
