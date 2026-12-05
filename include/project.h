#pragma once

#include <stddef.h>

#define MAX_PATH_LENGTH 256
#define MAX_MODULE_COUNT 100

typedef struct {
    char root[MAX_PATH_LENGTH];
    char modules[MAX_MODULE_COUNT][MAX_PATH_LENGTH];
    size_t module_count;
} Project;
