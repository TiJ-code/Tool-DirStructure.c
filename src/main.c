#include "input.h"
#include "template.h"
#include "config.h"

#include <stdio.h>

int main(void) {
    Project project;

    if (!read_project(&project)) {
        return 1;
    }

    puts("\nCreating structure...");

    if (!create_structure_from_template(
        TEMPLATE_FILE,
        &project
    )) {
        return 1;
    }

    puts("Done.");
    return 0;
}