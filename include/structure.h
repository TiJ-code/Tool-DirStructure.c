#ifndef STRUCTURE_H
#define STRUCTURE_H

#include <stdint.h>

#include <libxml2/libxml/tree.h>

#define MAX 256
#define MAX_MODULES 100

typedef int32_t int32;

void replace(char *dst, const char *src, const char *find, const char *repl);
void resolve_path(char *out, const char *pattern, const char *root,
                  const char *module);
void create_dirs(xmlNode *dirs, const char *root, char modules[][MAX],
                 int moduleCount);

#endif
