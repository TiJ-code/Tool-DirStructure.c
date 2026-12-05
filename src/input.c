#include "input.h"

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define END_WORD "#END"

bool read_word(char *buffer, const size_t buffer_size) {
    if (buffer_size > INT_MAX ||
        fgets(buffer, (int)buffer_size, stdin) == NULL) {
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

        Module *module = &project->modules[project->module_count];

        if (!read_word(module->name, sizeof(module->name))) {
            return false;
        }

        if (strcmp(module->name, END_WORD) == 0) {
            return true;
        }

        project->module_count++;
    }

    return true;
}
