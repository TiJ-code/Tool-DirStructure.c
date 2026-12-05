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

static bool directory_ready(const char *path) {
    const DirectoryResult result = ensure_directory(path);

    switch (result) {
        case DIRECTORY_OK:
        case DIRECTORY_ALREADY_EXISTS:
            return true;

        case DIRECTORY_CREATE_FAILED:
            return false;
    }

    return false;
}

static bool create_dirs_node(
    const AppConfig *config,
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

    for (size_t i = 0; i < project->module_count && i < config->max_module_count; i++) {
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

        if (!directory_ready(project->root) ||
            !directory_ready(base_path)) {
            success = false;
            continue;
        }

        for (const xmlNode *child = dirs_node->children;
             child != NULL;
             child = child->next) {
            if (child->type != XML_ELEMENT_NODE) {
                continue;
            }

            if (strcmp((const char *)child->name, XML_TAG_DIR) != 0) {
                fprintf(
                    stderr,
                    "Warning: unknown element <%s> inside <dirs>\n",
                    (const char *)child->name
                );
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

            if (!join_path(
                directory_path,
                sizeof(directory_path),
                base_path,
                (const char *)name
            )) {
                fprintf(stderr, "Directory path is too long\n");
                success = false;
            } else if (!directory_ready(directory_path)) {
                success = false;
            }

            xmlFree(name);
        }
    }

    xmlFree(path_attribute);
    return success;
}

static bool create_structure_from_document(
    const AppConfig *config,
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

    if (root_node->type != XML_ELEMENT_NODE) {
        fprintf(stderr, "The XML template root is not an element\n");
        return false;
    }

    bool success = true;

    for (const xmlNode *node = root_node->children;
         node != NULL;
         node = node->next) {
        if (node->type != XML_ELEMENT_NODE) {
            continue;
        }

        if (strcmp((const char *)node->name, XML_TAG_DIRS) == 0) {
            if (!create_dirs_node(config, node, project)) {
                success = false;
            }
        } else {
            fprintf(
                stderr,
                "Warning: unknown element <%s> in XML template\n",
                (const char *)node->name
            );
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
    const AppConfig *config,
    const XmlTemplate *template,
    const Project *project
) {
    if (config == NULL || template == NULL ||
        template->document == NULL || project == NULL) {
        return false;
    }

    return create_structure_from_document(
        config,
        template->document,
        project
    );
}