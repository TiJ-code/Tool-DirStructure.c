#include "schema_internal.h"

static bool validate_attribute_definition(const xmlNode *node) {
    static const char *const allowed[] = {
        ATTRIBUTE_NAME,
        ATTRIBUTE_REQUIRED,
        ATTRIBUTE_VALUE
    };

    if (!has_only_properties(node, allowed, 3)) {
        return false;
    }

    xmlChar *name = property(node, ATTRIBUTE_NAME);
    bool required = false;
    const bool valid = name != NULL &&
        xmlStrlen(name) > 0 &&
        parse_boolean(node, ATTRIBUTE_REQUIRED, &required);

    xmlFree(name);
    return valid;
}

static bool validate_child_definition(
    const StructureSchema *schema,
    const xmlNode *node
) {
    static const char *const allowed[] = {
        ATTRIBUTE_NAME,
        ATTRIBUTE_MIN,
        ATTRIBUTE_MAX
    };

    if (!has_only_properties(node, allowed, 3)) {
        return false;
    }

    xmlChar *name = property(node, ATTRIBUTE_NAME);
    Occurrence occurrence;
    const bool valid = name != NULL &&
        xmlStrlen(name) > 0 &&
        parse_occurrence(node, &occurrence) &&
        element_definition(schema, name) != NULL;

    if (!valid) {
        fprintf(stderr, "Invalid child definition in schema\n");
    }

    xmlFree(name);
    return valid;
}

static bool validate_element_definition(
    const StructureSchema *schema,
    const xmlNode *node
) {
    static const char *const allowed[] = {
        ATTRIBUTE_NAME,
        ATTRIBUTE_MIN,
        ATTRIBUTE_MAX
    };

    if (!has_only_properties(node, allowed, 3)) {
        return false;
    }

    xmlChar *name = property(node, ATTRIBUTE_NAME);
    Occurrence occurrence;
    bool valid = name != NULL &&
        xmlStrlen(name) > 0 &&
        parse_occurrence(node, &occurrence);
    size_t attribute_count = 0;
    size_t child_count = 0;

    for (const xmlNode *child = node->children;
         valid && child != NULL;
         child = child->next) {
        if (!has_only_whitespace(child)) {
            valid = false;
            break;
        }

        if (child->type != XML_ELEMENT_NODE) {
            continue;
        }

        if (name_is(child, SCHEMA_ATTRIBUTE_DEFINITION_TAG)) {
            attribute_count++;
            valid = validate_attribute_definition(child);
        } else if (name_is(child, SCHEMA_CHILD_DEFINITION_TAG)) {
            child_count++;
            valid = validate_child_definition(schema, child);
        } else {
            valid = false;
        }
    }

    if (valid) {
        for (const xmlNode *first = node->children;
             first != NULL;
             first = first->next) {
            if (!name_is(first, SCHEMA_ATTRIBUTE_DEFINITION_TAG) &&
                !name_is(first, SCHEMA_CHILD_DEFINITION_TAG)) {
                continue;
            }

            const char *definition_tag = name_is(
                first,
                SCHEMA_ATTRIBUTE_DEFINITION_TAG
            ) ? SCHEMA_ATTRIBUTE_DEFINITION_TAG : SCHEMA_CHILD_DEFINITION_TAG;
            xmlChar *first_name = property(first, ATTRIBUTE_NAME);

            for (const xmlNode *second = first->next;
                 second != NULL;
                 second = second->next) {
                if (!name_is(second, definition_tag)) {
                    continue;
                }

                xmlChar *second_name = property(second, ATTRIBUTE_NAME);
                const bool duplicate = first_name != NULL &&
                    second_name != NULL &&
                    xmlStrcmp(first_name, second_name) == 0;

                xmlFree(second_name);

                if (duplicate) {
                    valid = false;
                    break;
                }
            }

            xmlFree(first_name);

            if (!valid) {
                break;
            }
        }
    }

    (void)attribute_count;
    (void)child_count;
    xmlFree(name);
    return valid;
}

bool validate_schema_definition(
    const StructureSchema *schema
) {
    const xmlNode *schema_root = xmlDocGetRootElement(schema->document);
    const xmlNode *root = root_definition(schema);
    size_t root_count = 0;

    if (schema_root == NULL || root == NULL) {
        fprintf(stderr, "Schema must contain one <root> definition\n");
        return false;
    }

    for (const xmlNode *node = schema_root->children;
         node != NULL;
         node = node->next) {
        if (!has_only_whitespace(node)) {
            return false;
        }

        if (node->type != XML_ELEMENT_NODE) {
            continue;
        }

        if (name_is(node, SCHEMA_ROOT_DEFINITION_TAG)) {
            root_count++;
        } else if (!name_is(node, SCHEMA_ELEMENT_DEFINITION_TAG)) {
            fprintf(
                stderr,
                "Unknown schema element <%s>\n",
                (const char *)node->name
            );
            return false;
        }
    }

    if (root_count != 1) {
        fprintf(stderr, "Schema must contain exactly one <root>\n");
        return false;
    }

    static const char *const root_allowed[] = {
        ATTRIBUTE_NAME,
        ATTRIBUTE_REQUIRED
    };

    bool root_required = false;
    xmlChar *root_name = property(root, ATTRIBUTE_NAME);
    const bool root_valid = has_only_properties(root, root_allowed, 2) &&
        root_name != NULL &&
        xmlStrlen(root_name) > 0 &&
        parse_boolean(root, ATTRIBUTE_REQUIRED, &root_required) &&
        root_required;

    xmlFree(root_name);

    if (!root_valid) {
        fprintf(stderr, "Invalid <root> definition\n");
        return false;
    }

    for (const xmlNode *node = root->children;
         node != NULL;
         node = node->next) {
        if (!has_only_whitespace(node)) {
            return false;
        }

        if (node->type == XML_ELEMENT_NODE &&
            !name_is(node, SCHEMA_ATTRIBUTE_DEFINITION_TAG) &&
            !name_is(node, SCHEMA_CHILD_DEFINITION_TAG)) {
            fprintf(
                stderr,
                "Only <attribute> and <child> are valid inside <root>\n"
            );
            return false;
        }

        if (name_is(node, SCHEMA_ATTRIBUTE_DEFINITION_TAG) &&
            !validate_attribute_definition(node)) {
            return false;
        }

        if (name_is(node, SCHEMA_CHILD_DEFINITION_TAG) &&
            !validate_child_definition(schema, node)) {
            return false;
        }
    }

    for (const xmlNode *first = schema_root->children;
         first != NULL;
         first = first->next) {
        if (!name_is(first, SCHEMA_ELEMENT_DEFINITION_TAG)) {
            continue;
        }

        if (!validate_element_definition(schema, first)) {
            return false;
        }

        xmlChar *first_name = property(first, ATTRIBUTE_NAME);

        for (const xmlNode *second = first->next;
             second != NULL;
             second = second->next) {
            if (!name_is(second, SCHEMA_ELEMENT_DEFINITION_TAG)) {
                continue;
            }

            xmlChar *second_name = property(second, ATTRIBUTE_NAME);
            const bool duplicate = first_name != NULL &&
                second_name != NULL &&
                xmlStrcmp(first_name, second_name) == 0;

            xmlFree(second_name);

            if (duplicate) {
                fprintf(stderr, "Duplicate element definition\n");
                xmlFree(first_name);
                return false;
            }
        }

        xmlFree(first_name);
    }

    return true;
}
