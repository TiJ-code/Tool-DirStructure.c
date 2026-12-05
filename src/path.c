#include "path.h"
#include "config.h"

#include <string.h>

static bool copy_text(
    char *destination,
    size_t destination_size,
    const char *source,
    size_t source_length
) {
    if (source_length >= destination_size) {
        return false;
    }

    memcpy(destination, source, source_length);
    destination[source_length] = '\0';

    return true;
}

static bool append_text(
    char *destination,
    size_t destination_size,
    size_t *length,
    const char *source,
    size_t source_length
) {
    if (*length >= destination_size || source_length > destination_size - *length - 1) {
        return false;
    }

    memcpy(destination + *length, source, source_length);
    *length += source_length;
    destination[*length] = '\0';

    return true;
}

bool replace_token(
    char *destination,
    const size_t destination_size,
    const char *source,
    const char *token,
    const char *replacement
) {
    const char *match = strstr(source, token);

    if (match == NULL) {
        return copy_text(destination, destination_size, source, strlen(source));
    }

    const size_t prefix_length = (size_t)(match - source);
    const size_t token_length = strlen(token);
    const size_t replacement_length = strlen(replacement);
    const size_t suffix_length = strlen(match + token_length);

    size_t output_length = 0;

    destination[0] = '\0';

    if (!append_text(destination, destination_size, &output_length, source, prefix_length)) {
        return false;
    }

    if (!append_text(destination, destination_size, &output_length, replacement, replacement_length)) {
        return false;
    }

    return append_text(destination, destination_size, &output_length, match + token_length, suffix_length);
}

bool resolve_path(
    char *output,
    const size_t output_size,
    const char *pattern,
    const char *root,
    const char *module
) {
    char root_path[PATH_BUFFER_SIZE];

    if (!validate_path_pattern(pattern)) {
        return false;
    }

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

bool validate_path_pattern(const char *pattern) {
    if (pattern == NULL) {
        return false;
    }

    const char *module_token = strstr(pattern, "!MODULES");
    if (module_token == NULL) {
        return true;
    }

    const char *root_token = strstr(pattern, "!ROOT");
    return root_token != NULL && root_token < module_token;
}

bool join_path(
    char *output,
    const size_t output_size,
    const char *parent,
    const char *child
) {
    size_t output_length = 0;

    output[0] = '\0';

    if (!append_text(
            output,
            output_size,
            &output_length,
            parent,
            strlen(parent)
        )) {
        return false;
    }

    if (!append_text(
            output,
            output_size,
            &output_length,
            "/",
            1
        )) {
        return false;
    }

    return append_text(
        output,
        output_size,
        &output_length,
        child,
        strlen(child)
    );
}
