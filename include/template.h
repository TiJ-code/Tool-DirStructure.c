#pragma once

#include <stdbool.h>
#include <libxml/tree.h>

#include "project.h"
#include "config.h"

typedef struct {
    xmlDoc *document;
} XmlTemplate;

typedef struct {
    xmlDoc *document;
} StructureSchema;

bool xml_template_open(
    XmlTemplate *template,
    const char *path
);

void xml_template_close(XmlTemplate *template);

bool xml_template_create_structure(
    const XmlTemplate *template,
    const Project *project
);


bool structure_schema_open(
    const AppConfig *config,
    StructureSchema *schema
);

bool structure_schema_validation(
    const AppConfig *config,
    StructureSchema *schema,
    const XmlTemplate *template
);

void structure_schema_close(StructureSchema *schema);