#pragma once

#define PATH_BUFFER_SIZE 1024
#define DIRECTORY_PATH_SIZE 2048

typedef struct {
    const char *template_path;
    const char *end_word;
} AppConfig;

AppConfig app_config_default(void);
