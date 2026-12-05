#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>

#define PATH_BUFFER_SIZE 1024
#define DIRECTORY_PATH_SIZE 2048

typedef struct {
    const char *template_path;
    const char *end_word;
    size_t max_module_count;
} AppConfig;

AppConfig app_config_default(void);

#endif
