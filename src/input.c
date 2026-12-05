#include "input.h"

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
    return buffer[0] != '\0';
}

bool validate_name(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return false;
    }

    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
        return false;
    }

    return strchr(name, '/') == NULL;
}

bool read_project(const AppConfig *config, Project *project) {
    if (project == NULL || config == NULL ||
        config->max_module_count > MAX_MODULE_COUNT) {
        return false;
    }

    project->module_count = 0;

    printf("Root dir:\n> ");

    if (!read_word(project->root, sizeof(project->root))) {
        return false;
    }

    if (!validate_name(project->root)) {
        fprintf(stderr, "Invalid root directory name\n");
        return false;
    }

    printf("\nModules (exit: %s):\n", config->end_word);

    while (project->module_count < config->max_module_count) {
        printf("> ");

        Module *module = &project->modules[project->module_count];

        if (!read_word(module->name, sizeof(module->name))) {
            return false;
        }

        if (strcmp(module->name, config->end_word) == 0) {
            return true;
        }

        if (!validate_name(module->name)) {
            fprintf(stderr, "Invalid module name: %s\n", module->name);
            return false;
        }

        project->module_count++;
    }

    return true;
}
