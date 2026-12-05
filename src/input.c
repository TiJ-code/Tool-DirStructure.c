#include "input.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define END_WORD "#END"

bool read_word(char *buffer, const size_t buffer_size) {
    if (fgets(buffer, (int32_t) buffer_size, stdin) == NULL) {
        return false;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer[0] != '\0';
}

bool read_project(Project *project) {
    project->module_count = 0;

    printf("Root dir:\n> ");

    if (!read_word(project->root, sizeof(project->root))) {
        return false;
    }

    printf("\nModules (exit: %s):\n", END_WORD);

    while (project->module_count < MAX_MODULE_COUNT) {
        printf("> ");

        char input[256];

        if (!read_word(input, sizeof(input))) {
            return false;
        }

        if (strcmp(input, END_WORD) == 0) {
            return true;
        }

        snprintf(
            project->modules[project->module_count],
            sizeof(project->modules[project->module_count]),
            "%s",
            input
        );

        project->module_count++;
    }

    return true;
}
