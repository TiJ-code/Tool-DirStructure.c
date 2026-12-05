#include "config.h"
#include "project.h"

AppConfig app_config_default(void) {
    return (AppConfig) {
        .template_path = "template.xml",
        .end_word = "#END",
        .max_module_count = MAX_MODULE_COUNT
    };
}
