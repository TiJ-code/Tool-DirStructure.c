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
    const Project *project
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

    for (size_t i = 0; i < project->module_count; i++) {
        const Module *module = &project->modules[i];
        char base_path[PATH_BUFFER_SIZE];

        if (!resolve_path(
                base_path,
                sizeof(base_path),
                (const char *)path_attribute,
                project->root,
                module->name
            )) {
            fprintf(stderr, "Resolved path is too long\n");
            success = false;
            continue;
        }

        if (!ensure_directory(project->root) ||
            !ensure_directory(base_path)) {
            success = false;
            continue;
        }

        for (const xmlNode *child = dirs_node->children;
             child != NULL;
             child = child->next) {
            if (child->type != XML_ELEMENT_NODE ||
                strcmp(
                    (const char *)child->name,
                    XML_TAG_DIR
                ) != 0) {
                continue;
            }

            xmlChar *name = xmlGetProp(
                (xmlNode *)child,
                (const xmlChar *)XML_ATTRIBUTE_NAME
            );

            if (name == NULL) {
                fprintf(
                    stderr,
                    "The <dir> element is missing its name attribute\n"
                );
                success = false;
                continue;
            }

            char directory_path[DIRECTORY_PATH_SIZE];

            const int written = snprintf(
                directory_path,
                sizeof(directory_path),
                "%s/%s",
                base_path,
                (const char *)name
            );

            if (written < 0 ||
                (size_t)written >= sizeof(directory_path)) {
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

static bool create_structure_from_document(
    const xmlDoc *document,
    const Project *project
) {
    const xmlNode *root_node = xmlDocGetRootElement(
        (xmlDoc *)document
    );

    if (root_node == NULL) {
        fprintf(stderr, "The XML template has no root element\n");
        return false;
    }

    bool success = true;

    for (const xmlNode *node = root_node->children;
         node != NULL;
         node = node->next) {
        if (node->type != XML_ELEMENT_NODE ||
            strcmp(
                (const char *)node->name,
                XML_TAG_DIRS
            ) != 0) {
            continue;
            }

        if (!create_dirs_node(node, project)) {
            success = false;
        }
         }

    return success;
}

bool xml_template_open(
    XmlTemplate *template,
    const char *path
) {
    if (template == NULL || path == NULL) {
        return false;
    }

    template->document = xmlReadFile(path, NULL, 0);

    if (template->document == NULL) {
        fprintf(stderr, "Could not load XML template: %s\n", path);
        return false;
    }

    return true;
}

void xml_template_close(XmlTemplate *template) {
    if (template == NULL || template->document == NULL) {
        return;
    }

    xmlFreeDoc(template->document);
    template->document = NULL;
}

bool xml_template_create_structure(
    const XmlTemplate *template,
    const Project *project
) {
    if (template == NULL || template->document == NULL || project == NULL) {
        return false;
    }

    return create_structure_from_document(
        (const xmlDoc *)template->document,
        project
    );
}