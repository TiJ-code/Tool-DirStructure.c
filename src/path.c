#include "path.h"
#include "config.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

bool replace_token(
    char *destination,
    const size_t destination_size,
    const char *source,
    const char *token,
    const char *replacement
) {
    const char *match = strstr(source, token);

    if (match == NULL) {
        return snprintf(destination, destination_size, "%s", source) < (int32_t) destination_size;
    }

    const size_t prefix_length = (size_t)(match - source);

    return snprintf(
        destination,
        destination_size,
        "%.*s%s%s",
        (int32_t) prefix_length,
        source,
        replacement,
        match + strlen(token)
    ) < (int32_t) destination_size;
}

bool resolve_path(
    char *output,
    const size_t output_size,
    const char *pattern,
    const char *root,
    const char *module) {
    char root_path[PATH_BUFFER_SIZE];

    if (!replace_token(
        root_path,
        sizeof(root_path),
        pattern,
        "!ROOT",
        root
    )) {
        return false;
    }

    return replace_token(
        output,
        output_size,
        root_path,
        "!MODULES",
        module
    );
}
