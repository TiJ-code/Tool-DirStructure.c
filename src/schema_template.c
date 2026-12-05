#include "schema_internal.h"

bool validate_node_attributes(
    const xmlNode *node,
    const xmlNode *definition
) {
    for (const xmlNode *rule = definition->children;
         rule != NULL;
         rule = rule->next) {
        if (!name_is(rule, SCHEMA_ATTRIBUTE_DEFINITION_TAG)) {
            continue;
        }

        xmlChar *name = property(rule, ATTRIBUTE_NAME);
        xmlChar *expected = property(rule, ATTRIBUTE_VALUE);
        bool required = false;
        parse_boolean(rule, ATTRIBUTE_REQUIRED, &required);

        xmlChar *actual = name == NULL ? nullptr : property(node, (const char *)name);

        if ((required && actual == NULL) ||
            (expected != NULL &&
             (actual == NULL || strcmp((const char *)actual, (const char *)expected) != 0))) {
            fprintf(
                stderr,
                "Invalid attribute '%s' on <%s>\n",
                name == NULL ? "(invalid)" : (const char *)name,
                (const char *)node->name
            );
            xmlFree(actual);
            xmlFree(expected);
            xmlFree(name);
            return false;
        }

        xmlFree(actual);
        xmlFree(expected);
        xmlFree(name);
    }

    for (const xmlAttr *actual = node->properties;
         actual != NULL;
         actual = actual->next) {
        bool declared = false;

        for (const xmlNode *rule = definition->children;
             rule != NULL;
             rule = rule->next) {
            if (!name_is(rule, SCHEMA_ATTRIBUTE_DEFINITION_TAG)) {
                continue;
            }

            xmlChar *declared_name = property(rule, ATTRIBUTE_NAME);
            declared = declared_name != NULL &&
                xmlStrcmp(actual->name, declared_name) == 0;
            xmlFree(declared_name);

            if (declared) {
                break;
            }
        }

        if (!declared) {
            fprintf(
                stderr,
                "Undeclared attribute '%s' on <%s>\n",
                (const char *)actual->name,
                (const char *)node->name
            );
            return false;
        }
    }

    return true;
}

bool validate_template_element(
    const StructureSchema *schema,
    const xmlNode *node,
    const xmlNode *definition
);

bool validate_children(
    const StructureSchema *schema,
    const xmlNode *node,
    const xmlNode *definition
) {
    for (const xmlNode *child = node->children;
         child != NULL;
         child = child->next) {
        if (!has_only_whitespace(child)) {
            fprintf(
                stderr,
                "Text is not allowed inside <%s>\n",
                (const char *)node->name
            );
            return false;
        }

        if (child->type != XML_ELEMENT_NODE) {
            continue;
        }

        const xmlNode *rule = child_definition(definition, child->name);
        const xmlNode *child_schema = element_definition(schema, child->name);

        if (rule == NULL || child_schema == NULL) {
            fprintf(
                stderr,
                "Element <%s> is not allowed inside <%s>\n",
                (const char *)child->name,
                (const char *)node->name
            );
            return false;
        }

        if (!validate_template_element(schema, child, child_schema)) {
            return false;
        }
    }

    for (const xmlNode *rule = definition->children;
         rule != NULL;
         rule = rule->next) {
        if (!name_is(rule, SCHEMA_CHILD_DEFINITION_TAG)) {
            continue;
        }

        xmlChar *name = property(rule, ATTRIBUTE_NAME);
        Occurrence occurrence;
        const bool valid_rule = name != NULL && parse_occurrence(rule, &occurrence);
        uint64_t count = 0;

        if (valid_rule) {
            for (const xmlNode *child = node->children;
                 child != NULL;
                 child = child->next) {
                if (child->type == XML_ELEMENT_NODE &&
                    xmlStrcmp(child->name, name) == 0) {
                    count++;
                }
            }
        }

        if (!valid_rule ||
            count < occurrence.minimum ||
            count > occurrence.maximum) {
            fprintf(
                stderr,
                "Invalid number of <%s> children inside <%s>\n",
                name == NULL ? "(invalid)" : (const char *)name,
                (const char *)node->name
            );
            xmlFree(name);
            return false;
        }

        xmlFree(name);
    }

    return true;
}

bool validate_template_element(
    const StructureSchema *schema,
    const xmlNode *node,
    const xmlNode *definition
) {
    return validate_node_attributes(node, definition) &&
        validate_children(schema, node, definition);
}
