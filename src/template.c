#include "template.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "filesystem.h"
#include "path.h"
#include "config.h"
#include "xml_template.h"

#include <libxml2/libxml/parser.h>
#include <libxml2/libxml/tree.h>

static bool create_dirs_node(
    const xmlNode *dirs_node,
    const char *root,
    const Module modules[],
    const size_t module_count
) {
    xmlChar *path_attribute = xmlGetProp(
        (xmlNode *)dirs_node,
        (const xmlChar *)XML_ATTRIBUTE_NAME
    );

    if (path_attribute == NULL) {
        fprintf(stderr, "The <dirs> element is missing its name attribute\n");
        return false;
    }

    bool success = true;

    for (size_t i = 0; i < module_count; i++) {
        const Module *module = &modules[i];
        char base_path[PATH_BUFFER_SIZE];

        if (!resolve_path(
            base_path,
            sizeof(base_path),
            (const char *)path_attribute,
            root,
            module->name
        )) {
            fprintf(stderr, "Resolved path is too long\n");
            success = false;
            continue;
        }

        if (!ensure_directory(root) || !ensure_directory(base_path)) {
            success = false;
            continue;
        }

        for (const xmlNode *child = dirs_node->children; child != NULL; child = child->next) {
            if (child->type != XML_ELEMENT_NODE || strcmp((const char *)child->name, XML_TAG_DIR) != 0) {
                continue;
            }

            xmlChar *name = xmlGetProp(
                (xmlNode *)child,
                (const xmlChar *)XML_ATTRIBUTE_NAME
            );

            if (name == NULL) {
                fprintf(stderr, "The <dir> element is missing its name attribute\n");
                success = false;
                continue;
            }

            char directory_path[DIRECTORY_PATH_SIZE];

            const int32_t written = snprintf(
                directory_path,
                sizeof(directory_path),
                "%s/%s",
                base_path,
                (const char *)name
            );

            if (written < 0 || (size_t) written >= sizeof(directory_path)) {
                fprintf(stderr, "Directory path is too long\n");
                success = false;
            } else if (!ensure_directory(directory_path)) {
                success = false;
            }

            xmlFree(name);
        }
    }

    xmlFree(path_attribute);
    return success;
}

bool create_structure_from_template(
    const char *template_path,
    const Project *project
) {
    xmlDoc *document = xmlReadFile(template_path, NULL, 0);

    if (document == NULL) {
        fprintf(stderr, "Could not load XML template: %s\n", template_path);
        return false;
    }

    const xmlNode *root_node = xmlDocGetRootElement(document);

    if (root_node == NULL) {
        fprintf(stderr, "The XML template has no root element\n");
        xmlFreeDoc(document);
        return false;
    }

    bool success = true;

    for (const xmlNode *node = root_node->children; node != NULL; node = node->next) {
        if (node->type != XML_ELEMENT_NODE || strcmp((const char *)node->name, XML_TAG_DIRS) != 0) {
            continue;
        }

        if (!create_dirs_node(
            node,
            project->root,
            project->modules,
            project->module_count
        )) {
            success = false;
        }
    }

    xmlFreeDoc(document);
    return success;
}