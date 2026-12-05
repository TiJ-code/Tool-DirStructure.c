#include "input.h"
#include "template.h"

#include <stdio.h>

int main(void) {
    Project project;
    const AppConfig config = app_config_default();
    XmlTemplate template = {0};

    if (!read_project(&config, &project)) {
        project_free(&project);
        return 1;
    }

    puts("\nCreating structure...");

    if (!xml_template_open(&template, config.template_path)) {
        project_free(&project);
        return 1;
    }

    const bool success = xml_template_create_structure(
        &template,
        &project
    );

    xml_template_close(&template);
    project_free(&project);

    if (!success) {
        return 1;
    }

    puts("Done.");
    return 0;
}