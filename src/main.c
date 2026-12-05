#include "input.h"
#include "template.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    Project project;
    AppConfig config = app_config_default();
    XmlTemplate template = {0};
    StructureSchema schema = {0};

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--template") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Missing file path after --template\n");
                return 1;
            }

            config.template_path = argv[++i];
        } else {
            fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            fprintf(stderr, "Usage: %s [--template FILE]\n", argv[0]);
            return 1;
        }
    }

    if (!structure_schema_open(&config, &schema)) {
        return 1;
    }

    if (!xml_template_open(&template, config.template_path)) {
        structure_schema_close(&schema);
        return 1;
    }

    if (!structure_schema_validation(&config, &schema, &template)) {
        fprintf(stderr, "XML template does not match the embedded schema\n");
        xml_template_close(&template);
        structure_schema_close(&schema);
        return 1;
    }

    if (!read_project(&config, &project)) {
        xml_template_close(&template);
        structure_schema_close(&schema);
        project_free(&project);
        return 1;
    }

    puts("\nCreating structure...");

    const bool success = xml_template_create_structure(
        &template,
        &project
    );

    xml_template_close(&template);
    structure_schema_close(&schema);
    project_free(&project);

    if (!success) {
        return 1;
    }

    puts("\nDone!");
    return 0;
}