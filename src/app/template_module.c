/*
 * Module template — copy this file and template_module.h to create a new module.
 * Steps:
 *   1. copy to your_module.c / your_module.h
 *   2. rename "template" to your module name
 *   3. register it in module_registry.c
 *   4. add your_module.c to the build (CMakeLists.txt and .vcxproj)
 *
 * Optional event handling: if your module reacts to events, subscribe in init:
 *   event_subscribe(EVENT_XXX, template_handle_event);
 */
#include "utils/log.h"
#include "core/event.h"
#include "template_module.h"

static void template_handle_event(event_t *evt) {
    // handle events your module subscribed to
}

int template_init(void) {
    // event_subscribe(EVENT_XXX, template_handle_event);  // optional
    return 0;
}

void template_update(void) {
    log_info("template tick");
}
