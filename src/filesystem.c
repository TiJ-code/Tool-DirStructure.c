#include "filesystem.h"

#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

bool ensure_directory(const char *path) {
    if (mkdir(path, 0755) == 0) {
        return true;
    }

    if (errno == EEXIST) {
        return true;
    }

    fprintf(stderr, "Could not create directory '%s': %m\n", path);
    return false;
}
