#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "project.h"
#include "config.h"

bool read_word(char *buffer, size_t buffer_size);
bool validate_name(const char *name);

bool read_project(const AppConfig *config, Project *project);
