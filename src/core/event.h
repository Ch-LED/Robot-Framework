#ifndef EVENT_H
#define EVENT_H

typedef enum {
    EVENT_NONE,
    EVENT_LOG_MESSAGE,
    EVENT_SYSTEM_PING,
} event_type_t;

typedef struct {
    event_type_t type;
    char data[64];
} event_t;

void event_publish(event_t *evt);
void event_process(void);

#endif
