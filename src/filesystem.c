#include "filesystem.h"

#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

DirectoryResult ensure_directory(const char *path) {
    if (mkdir(path, 0755) == 0) {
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
