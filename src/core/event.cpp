#include "event.h"
#include "utils/log.h"

#define EVENT_QUEUE_SIZE 16
#define MAX_SUBSCRIPTIONS 16

typedef struct {
    event_type_t type;
    event_handler_t handler;
} subscription_t;

typedef struct {
    event_t queue[EVENT_QUEUE_SIZE];
    int head;
    int tail;
    int count;
    subscription_t subs[MAX_SUBSCRIPTIONS];
    int sub_count;
} event_bus_t;

static event_bus_t g_bus;

void event_subscribe(event_type_t type, event_handler_t handler) {
    if (g_bus.sub_count >= MAX_SUBSCRIPTIONS) {
        log_error("subscription table full");
        return;
    }
    g_bus.subs[g_bus.sub_count].type = type;
    g_bus.subs[g_bus.sub_count].handler = handler;
    g_bus.sub_count++;
}

void event_publish(event_t *evt) {
    if (g_bus.count >= EVENT_QUEUE_SIZE) {
        log_error("event queue full");
        return;
    }
    g_bus.queue[g_bus.tail] = *evt;
    g_bus.tail = (g_bus.tail + 1) % EVENT_QUEUE_SIZE;
    g_bus.count++;
}

void event_process(void) {
    while (g_bus.count > 0) {
        event_t evt = g_bus.queue[g_bus.head];
        g_bus.head = (g_bus.head + 1) % EVENT_QUEUE_SIZE;
        g_bus.count--;

        for (int i = 0; i < g_bus.sub_count; i++) {
            if (g_bus.subs[i].type == evt.type) {
                g_bus.subs[i].handler(&evt);
            }
        }
    }
}
