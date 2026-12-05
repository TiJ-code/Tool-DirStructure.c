#include "input.h"
#include "template.h"

#include <stdio.h>
#include <string.h>

static const unsigned char version[] = {
#embed "../VERSION"
};

static void print_version() {
    size_t length = sizeof(version);

    while (length > 0 &&
           (version[length - 1] == '\n' || version[length - 1] == '\r')) {
        length--;
    }

    fwrite(version, 1, length, stdout);
    fputc('\n', stdout);
}

static void print_usage(const char *program_name, FILE *stream) {
    fprintf(
        stream,
        "Dir-Structure v%s\n"
        "Usage: %s [OPTIONS]\n"
        "\n"
        "Generate a directory structure from an XML template.\n"
        "\n"
        "Options:\n"
        "  --template <file.xml>  Use FILE instead of template.xml\n"
        "  --version              Print the program version\n"
        "  -h, --help             Print this help message\n",
        (const char *)version,
        program_name
    );
}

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
        } else if (strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0], stdout);
            return 0;
        } else {
            fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            print_usage(argv[0], stderr);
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