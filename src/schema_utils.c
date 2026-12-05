#include "schema_internal.h"

static const unsigned char schema_version_1[] = {
#embed "../resources/template.1.schema"
};

static const EmbeddedSchema embedded_schemas[] = {
    {
        .data = schema_version_1,
        .size = sizeof(schema_version_1),
        .filename = "template.1.schema"
    }
};

size_t embedded_schema_count(void) {
    return sizeof(embedded_schemas) / sizeof(embedded_schemas[0]);
}

xmlDoc *load_embedded_schema(const uint64_t version) {
    if (version == 0 || version > embedded_schema_count()) {
        return NULL;
    }

    const EmbeddedSchema *schema = &embedded_schemas[version - 1];

    return xmlReadMemory(
        (const char *)schema->data,
        (int)schema->size,
        schema->filename,
        NULL,
        XML_PARSE_NONET
    );
}

bool name_is(const xmlNode *node, const char *name) {
    return node != NULL &&
        node->type == XML_ELEMENT_NODE &&
        xmlStrcmp(node->name, BAD_CAST name) == 0;
}

xmlChar *property(const xmlNode *node, const char *name) {
    return xmlGetProp((xmlNode *)node, BAD_CAST name);
}

bool parse_version(const xmlNode *node, uint64_t *version) {
    xmlChar *text = property(node, ATTRIBUTE_VERSION);
    char *end = NULL;

    if (text == NULL) {
        return false;
    }

    errno = 0;
    const uintmax_t parsed = strtoumax(
        (const char *)text,
        &end,
        10
    );

    const bool valid = errno != ERANGE &&
        *end == '\0' &&
        parsed > 0 &&
        parsed <= SIZE_MAX;

    if (valid) {
        *version = (uint64_t)parsed;
    }

    xmlFree(text);
    return valid;
}

bool parse_boolean(
    const xmlNode *node,
    const char *name,
    bool *value
) {
    xmlChar *text = property(node, name);

    if (text == NULL) {
        return false;
    }

    if (strcmp((const char *)text, "true") == 0) {
        *value = true;
    } else if (strcmp((const char *)text, "false") == 0) {
        *value = false;
    } else {
        xmlFree(text);
        return false;
    }

    xmlFree(text);
    return true;
}

bool parse_occurrence(
    const xmlNode *node,
    Occurrence *occurrence
) {
    xmlChar *minimum_text = property(node, ATTRIBUTE_MIN);
    xmlChar *maximum_text = property(node, ATTRIBUTE_MAX);
    char *end = nullptr;

    if (minimum_text == NULL || maximum_text == NULL) {
        xmlFree(minimum_text);
        xmlFree(maximum_text);
        return false;
    }

    errno = 0;
    const uintmax_t minimum = strtoumax(
        (const char *)minimum_text,
        &end,
        10
    );

    if (errno == ERANGE || *end != '\0' || minimum > UINT64_MAX) {
        xmlFree(minimum_text);
        xmlFree(maximum_text);
        return false;
    }

    uint64_t maximum;

    if (strcmp((const char *)maximum_text, UNLIMITED) == 0) {
        maximum = UINT64_MAX;
    } else {
        errno = 0;
        end = nullptr;
        const uintmax_t parsed_maximum = strtoumax(
            (const char *)maximum_text,
            &end,
            10
        );

        if (errno == ERANGE || *end != '\0' || parsed_maximum > UINT64_MAX) {
            xmlFree(minimum_text);
            xmlFree(maximum_text);
            return false;
        }

        maximum = (uint64_t)parsed_maximum;
    }

    xmlFree(minimum_text);
    xmlFree(maximum_text);

    if ((uint64_t)minimum > maximum) {
        return false;
    }

    occurrence->minimum = (uint64_t)minimum;
    occurrence->maximum = maximum;
    return true;
}

bool has_only_properties(
    const xmlNode *node,
    const char *const *allowed,
    const size_t allowed_count
) {
    for (const xmlAttr *attribute = node->properties;
         attribute != NULL;
         attribute = attribute->next) {
        bool known = false;

        for (size_t i = 0; i < allowed_count; i++) {
            if (xmlStrcmp(attribute->name, BAD_CAST allowed[i]) == 0) {
                known = true;
                break;
            }
        }

        if (!known) {
            fprintf(
                stderr,
                "Unknown schema attribute '%s' on <%s>\n",
                (const char *)attribute->name,
                (const char *)node->name
            );
            return false;
        }
    }

    return true;
}

bool has_only_whitespace(const xmlNode *node) {
    if (node->type != XML_TEXT_NODE && node->type != XML_CDATA_SECTION_NODE) {
        return true;
    }

    for (const xmlChar *text = node->content; text != NULL && *text != '\0'; text++) {
        if (!xmlIsBlankNode(node)) {
            return false;
        }
    }

    return true;
}

const xmlNode *root_definition(
    const StructureSchema *schema
) {
    const xmlNode *schema_root = xmlDocGetRootElement(schema->document);

    if (schema_root == NULL) {
        return nullptr;
    }

    for (const xmlNode *node = schema_root->children;
         node != NULL;
         node = node->next) {
        if (name_is(node, SCHEMA_ROOT_DEFINITION_TAG)) {
            return node;
        }
    }

    return nullptr;
}

const xmlNode *element_definition(
    const StructureSchema *schema,
    const xmlChar *name
) {
    const xmlNode *schema_root = xmlDocGetRootElement(schema->document);

    if (schema_root == NULL) {
        return nullptr;
    }

    for (const xmlNode *node = schema_root->children;
         node != NULL;
         node = node->next) {
        if (!name_is(node, SCHEMA_ELEMENT_DEFINITION_TAG)) {
            continue;
        }

        xmlChar *definition_name = property(node, ATTRIBUTE_NAME);
        const bool matches = definition_name != NULL &&
            xmlStrcmp(definition_name, name) == 0;

        xmlFree(definition_name);

        if (matches) {
            return node;
        }
    }

    return nullptr;
}

const xmlNode *child_definition(
    const xmlNode *parent_definition,
    const xmlChar *name
) {
    for (const xmlNode *node = parent_definition->children;
         node != NULL;
         node = node->next) {
        if (!name_is(node, SCHEMA_CHILD_DEFINITION_TAG)) {
            continue;
        }

        xmlChar *definition_name = property(node, ATTRIBUTE_NAME);
        const bool matches = definition_name != NULL &&
            xmlStrcmp(definition_name, name) == 0;

        xmlFree(definition_name);

        if (matches) {
            return node;
        }
    }

    return nullptr;
}
