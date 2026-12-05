#pragma once

#include <stdbool.h>
#include <stddef.h>

#define MAX_PATH_LENGTH 256

typedef struct {
    char name[MAX_PATH_LENGTH];
} Module;

typedef struct {
    Module *items;
    size_t count;
    size_t capacity;
} ModuleList;

typedef struct {
    char root[MAX_PATH_LENGTH];
    ModuleList modules;
} Project;

void project_init(Project *project);

void project_free(Project *project);

bool project_add_module(Project *project, const char *name);
