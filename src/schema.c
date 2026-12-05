#include "schema_internal.h"
#include "path.h"
#include "xml_template.h"

static bool validate_template_paths(const xmlNode *template_root) {
    for (const xmlNode *node = template_root->children;
         node != NULL;
         node = node->next) {
        if (node->type != XML_ELEMENT_NODE ||
            !name_is(node, XML_TAG_DIRS)) {
            continue;
        }

        xmlChar *path = xmlGetProp(
            (xmlNode *)node,
            (const xmlChar *)ATTRIBUTE_NAME
        );

        const bool valid = path != NULL &&
            validate_path_pattern((const char *)path);
        xmlFree(path);

        if (!valid) {
            fprintf(
                stderr,
                "Template path must contain !ROOT before !MODULES\n"
            );
            return false;
        }
    }

    return true;
}

bool structure_schema_open(
    const AppConfig *config,
    StructureSchema *schema
) {
    (void)config;

    if (schema == NULL) {
        return false;
    }

    schema->document = load_embedded_schema(1);

    if (schema->document == NULL) {
        fprintf(stderr, "Could not parse embedded schema\n");
        return false;
    }

    const xmlNode *root = xmlDocGetRootElement(schema->document);
    const bool valid = root != NULL &&
        name_is(root, SCHEMA_ROOT_TAG) &&
        validate_schema_definition(schema);

    if (!valid) {
        fprintf(stderr, "Embedded schema is invalid\n");
        structure_schema_close(schema);
    }

    return valid;
}

bool structure_schema_validation(
    const AppConfig *config,
    StructureSchema *schema,
    const XmlTemplate *template
) {
    (void)config;

    if (schema == NULL || template == NULL ||
        template->document == NULL) {
        return false;
    }

    const xmlNode *template_root = xmlDocGetRootElement(template->document);
    uint64_t version = 0;

    if (template_root == NULL ||
        !parse_version(template_root, &version) ||
        version > embedded_schema_count()) {
        fprintf(stderr, "No embedded schema exists for template version\n");
        return false;
    }

    structure_schema_close(schema);
    schema->document = load_embedded_schema(version);

    if (schema->document == NULL ||
        !validate_schema_definition(schema)) {
        fprintf(stderr, "Embedded schema is invalid\n");
        structure_schema_close(schema);
        return false;
    }

    const xmlNode *schema_root = root_definition(schema);
    xmlChar *expected_name = schema_root == NULL
        ? nullptr
        : property(schema_root, ATTRIBUTE_NAME);

    const bool valid = schema_root != NULL &&
        template_root != NULL &&
        expected_name != NULL &&
        xmlStrcmp(template_root->name, expected_name) == 0 &&
        validate_node_attributes(template_root, schema_root) &&
        validate_children(schema, template_root, schema_root) &&
        validate_template_paths(template_root);

    xmlFree(expected_name);
    return valid;
}

void structure_schema_close(StructureSchema *schema) {
    if (schema == NULL || schema->document == NULL) {
        return;
    }

    xmlFreeDoc(schema->document);
    schema->document = nullptr;
}
