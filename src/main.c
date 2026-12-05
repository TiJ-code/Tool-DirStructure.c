#include "input.h"
#include "template.h"

#include <stdio.h>

#define MAX_MODULES 100
#define MAX_NAME_LENGTH 256

int main(void) {
    char root[MAX_NAME_LENGTH];
    char modules[MAX_MODULES][MAX_NAME_LENGTH];
    size_t module_count;

    printf("Root dir:\n> ");

    if (!read_word(root, sizeof(root))) {
        return 1;
    }

    printf("\nModules (exit: #END):\n");

    if (!read_modules(modules, MAX_MODULES, &module_count)) {
        return 1;
    }

    if (!create_structure_from_template(
        "template.xml",
        root,
        modules,
        module_count
    )) {
        return 1;
    }

    puts("Done.");
    return 0;
}