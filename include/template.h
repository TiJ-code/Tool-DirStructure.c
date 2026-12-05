#pragma once

#include <stdbool.h>
#include <libxml/tree.h>

#include "project.h"
#include "config.h"

typedef struct {
    xmlDoc *document;
} XmlTemplate;

bool xml_template_open(
    XmlTemplate *template,
    const char *path
);

void xml_template_close(XmlTemplate *template);

bool xml_template_create_structure(
    const AppConfig *config,
    const XmlTemplate *template,
    const Project *project
);
