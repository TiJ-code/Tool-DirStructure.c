#include "template.h"

#include <errno.h>
#include <inttypes.h>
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

static bool validate_template_version(const xmlNode *root_node) {
    xmlChar *version = xmlGetProp(
        (xmlNode *)root_node,
        (const xmlChar *)XML_ATTRIBUTE_VERSION
    );

    if (version == NULL) {
        fprintf(stderr, "The XML template is missing its version attribute\n");
        return false;
    }

    char *end = NULL;
    errno = 0;
    const uintmax_t parsed = strtoumax(
        (const char *)version,
        &end,
        10
    );
    const bool parsed_valid = errno != ERANGE &&
        *end == '\0' &&
        parsed > 0;
    char *maximum_end = NULL;
    errno = 0;
    const uintmax_t maximum = strtoumax(
        XML_TEMPLATE_VERSION,
        &maximum_end,
        10
    );
    const bool valid = parsed_valid &&
        errno != ERANGE &&
        *maximum_end == '\0' &&
        parsed <= maximum;

    xmlFree(version);

    if (!valid) {
        fprintf(stderr, "XML template format version is not compatible\n");
    }

    return valid;
}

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

    if (!validate_path_pattern((const char *)path_attribute)) {
        fprintf(
            stderr,
            "Template path must contain !ROOT before !MODULES\n"
        );
        xmlFree(path_attribute);
        return false;
    }

    bool success = true;

    for (size_t i = 0; i < project->modules.count; i++) {
        const Module *module = &project->modules.items[i];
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

        printf("Created: %s\n", base_path);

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
            } else {
                printf("Created: %s\n", directory_path);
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
            if (!create_dirs_node(node, project)) {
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

    const xmlNode *root_node = xmlDocGetRootElement(template->document);

    if (root_node == NULL) {
        fprintf(stderr, "The XML template has no root element\n");
        xml_template_close(template);
        return false;
    }

    if (!validate_template_version(root_node)) {
        xml_template_close(template);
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
        template->document,
        project
    );
}