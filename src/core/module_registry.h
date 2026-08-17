#ifndef MODULE_REGISTRY_H
#define MODULE_REGISTRY_H

#include "module.h"

extern module_t modules[];
extern int module_count;

int module_init_all(void);
void module_update_all(void);

#endif
