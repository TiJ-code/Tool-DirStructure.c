#include "input.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

bool read_word(char *buffer, const size_t buffer_size) {
    if (buffer == NULL || buffer_size == 0) {
        return false;
    }

    if (buffer_size > INT_MAX ||
        fgets(buffer, (int32_t)buffer_size, stdin) == NULL) {
        return false;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int32_t character;

        while ((character = getchar()) != '\n' && character != EOF) {
        }

        return false;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    const char *start = buffer;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }

    char *end = buffer + strlen(buffer);
    while (end > start && isspace((unsigned char)end[-1])) {
        end--;
    }

    *end = '\0';
    memmove(buffer, start, (size_t)(end - start) + 1);
    return true;
}

bool validate_name(const char *name) {
    return name != NULL;
}

bool read_project(const AppConfig *config, Project *project) {
    if (project == NULL || config == NULL) {
        return false;
    }

    project_init(project);

    printf("Root dir:\n> ");

    if (!read_word(project->root, sizeof(project->root))) {
        return false;
    }

    if (project->root[0] == '\0' || !validate_name(project->root)) {
        fprintf(stderr, "Invalid root directory name\n");
        return false;
    }

    printf("\nModules (exit: %s):\n", config->end_word);

    while (true) {
        char module_name[MAX_PATH_LENGTH];

        printf("> ");

        if (!read_word(module_name, sizeof(module_name))) {
            return false;
        }

        if (strcmp(module_name, config->end_word) == 0) {
            return true;
        }

        if (!validate_name(module_name)) {
            fprintf(stderr, "Invalid module name: %s\n", module_name);
            return false;
        }

        if (!project_add_module(project, module_name)) {
            return false;
        }
    }

    return true;
}
