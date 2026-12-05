#include "project.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define PROJECT__INITIAL_MODULE_CAPACITY 8

void project_init(Project *project) {
    if (project == NULL) {
        return;
    }

    project->root[0] = '\0';
    project->modules.items = NULL;
    project->modules.count = 0;
    project->modules.capacity = 0;
}

void project_free(Project *project) {
    if (project == NULL) {
        return;
    }

    free(project->modules.items);

    project->modules.items = NULL;
    project->modules.count = 0;
    project->modules.capacity = 0;
}

bool project_add_module(Project *project, const char *name) {
    if (project == NULL || name == NULL) {
        return false;
    }

    if (project->modules.count == project->modules.capacity) {
        const size_t new_capacity = project->modules.capacity == 0
            ? PROJECT__INITIAL_MODULE_CAPACITY
            : project->modules.capacity * 2;

        Module *new_items = realloc(
            project->modules.items,
            new_capacity * sizeof(Module)
        );

        if (new_items == NULL) {
            fprintf(stderr, "Could not allocate memory for module\n");
            return false;
        }

        project->modules.items = new_items;
        project->modules.capacity = new_capacity;
    }

    Module *module = &project->modules.items[project->modules.count];

    const int32_t written = snprintf(
        module->name,
        sizeof(module->name),
        "%s",
        name
    );

    if (written < 0) {
        fprintf(stderr, "Module name could not be written: %s\n", name);
        return false;
    } else if ((size_t)written >= sizeof(module->name)) {
        fprintf(stderr, "Module name is too long: %s\n", name);
        return false;
    }

    project->modules.count++;
    return true;
}