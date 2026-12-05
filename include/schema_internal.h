#pragma once

#include "template.h"

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <libxml/parser.h>
#include <libxml/tree.h>

#define SCHEMA_ROOT_TAG "structure-schema"
#define SCHEMA_ROOT_DEFINITION_TAG "root"
#define SCHEMA_ELEMENT_DEFINITION_TAG "element"
#define SCHEMA_ATTRIBUTE_DEFINITION_TAG "attribute"
#define SCHEMA_CHILD_DEFINITION_TAG "child"

#define ATTRIBUTE_NAME "name"
#define ATTRIBUTE_VERSION "version"
#define ATTRIBUTE_REQUIRED "required"
#define ATTRIBUTE_VALUE "value"
#define ATTRIBUTE_MIN "min"
#define ATTRIBUTE_MAX "max"

#define UNLIMITED "unlimited"

typedef struct {
    uint64_t minimum;
    uint64_t maximum;
} Occurrence;

typedef struct {
    const unsigned char *data;
    size_t size;
    const char *filename;
} EmbeddedSchema;

bool name_is(const xmlNode *node, const char *name);
xmlChar *property(const xmlNode *node, const char *name);
bool parse_version(const xmlNode *node, uint64_t *version);
bool parse_boolean(const xmlNode *node, const char *name, bool *value);
bool parse_occurrence(const xmlNode *node, Occurrence *occurrence);
bool has_only_properties(const xmlNode *node, const char *const *allowed, size_t allowed_count);
bool has_only_whitespace(const xmlNode *node);
const xmlNode *root_definition(const StructureSchema *schema);
const xmlNode *element_definition(const StructureSchema *schema, const xmlChar *name);
const xmlNode *child_definition(const xmlNode *parent_definition, const xmlChar *name);
size_t embedded_schema_count(void);
xmlDoc *load_embedded_schema(uint64_t version);
bool validate_schema_definition(const StructureSchema *schema);
bool validate_node_attributes(const xmlNode *node, const xmlNode *definition);
bool validate_children(const StructureSchema *schema, const xmlNode *node, const xmlNode *definition);
