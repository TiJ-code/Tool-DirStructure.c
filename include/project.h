#pragma once

#include <stddef.h>

#define MAX_PATH_LENGTH 256
#define MAX_MODULE_COUNT 100

typedef struct {
    char name[MAX_PATH_LENGTH];
} Module;

typedef struct {
    char root[MAX_PATH_LENGTH];
    Module modules[MAX_MODULE_COUNT];
    size_t module_count;
} Project;
