#include "filesystem.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#endif

static int make_directory(const char *path) {
#ifdef _WIN32
    return _mkdir(path);
#else
    return mkdir(path, 0755);
#endif
}

static DirectoryResult ensure_single_directory(const char *path) {
    if (make_directory(path) == 0) {
        return DIRECTORY_OK;
    }

    if (errno == EEXIST) {
        struct stat info;

        if (stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
            return DIRECTORY_ALREADY_EXISTS;
        }
    }

    fprintf(stderr, "Could not create directory '%s': %m\n", path);
    return DIRECTORY_CREATE_FAILED;
}

DirectoryResult ensure_directory(const char *path) {
    if (path == NULL || path[0] == '\0') {
        errno = ENOENT;
        fprintf(stderr, "Could not create directory '%s': %m\n", path == NULL ? "(null)" : path);
        return DIRECTORY_CREATE_FAILED;
    }

    char *working_path = strdup(path);

    if (working_path == NULL) {
        errno = ENOMEM;
        fprintf(stderr, "Could not create directory '%s': %m\n", path);
        return DIRECTORY_CREATE_FAILED;
    }

    DirectoryResult result = DIRECTORY_OK;
    char *separator = working_path;

    while ((separator = strchr(separator, '/')) != NULL) {
        *separator = '\0';

        if (working_path[0] != '\0') {
            result = ensure_single_directory(working_path);

            if (result == DIRECTORY_CREATE_FAILED) {
                free(working_path);
                return result;
            }
        }

        *separator = '/';
        separator++;
    }

    result = ensure_single_directory(working_path);
    free(working_path);
    return result;
}
