/*
 * Module template — copy this file and template_module.h to create a new module.
 * Steps:
 *   1. copy to your_module.c / your_module.h
 *   2. rename "template" to your module name
 *   3. register it in module_registry.c
 *   4. add your_module.c to the build (CMakeLists.txt and .vcxproj)
 */
#include "utils/log.h"
#include "template_module.h"

int template_init(void) {
    log_info("template init ok");
    return 0;
}

void template_update(void) {
    log_info("template tick");
}
