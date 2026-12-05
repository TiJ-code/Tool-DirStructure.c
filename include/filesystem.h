#pragma once

#include <stdbool.h>

typedef enum {
    DIRECTORY_OK,
    DIRECTORY_ALREADY_EXISTS,
    DIRECTORY_CREATE_FAILED
} DirectoryResult;

DirectoryResult ensure_directory(const char *path);
