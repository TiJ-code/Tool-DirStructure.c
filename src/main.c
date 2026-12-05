#include "input.h"
#include "template.h"
#include "config.h"

#include <stdio.h>

int main(void) {
    Project project;
    XmlTemplate template = {0};

    if (!read_project(&project)) {
        return 1;
    }

    puts("\nCreating structure...");

    if (!xml_template_open(&template, TEMPLATE_FILE)) {
        return 1;
    }

    const bool success = xml_template_create_structure(&template, &project);

    xml_template_close(&template);

    if (!success) {
        return 1;
    }

    puts("Done.");
    return 0;
}