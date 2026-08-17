#ifndef MODULE_H
#define MODULE_H

typedef struct {
    const char *name;
    int (*init)(void);
    void (*update)(void);
} module_t;

#endif
