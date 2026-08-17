#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    const char *robot_name;
    int tick_interval_ms;
} robot_config_t;

extern robot_config_t g_config;

#endif
