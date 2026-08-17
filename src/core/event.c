#include "event.h"
#include "utils/log.h"

#define EVENT_QUEUE_SIZE 16

static event_t queue[EVENT_QUEUE_SIZE];
static int head = 0;
static int tail = 0;
static int count = 0;

void event_publish(event_t *evt) {
    if (count >= EVENT_QUEUE_SIZE) {
        log_error("event queue full");
        return;
    }
    queue[tail] = *evt;
    tail = (tail + 1) % EVENT_QUEUE_SIZE;
    count++;
}

void event_process(void) {
    while (count > 0) {
        event_t evt = queue[head];
        head = (head + 1) % EVENT_QUEUE_SIZE;
        count--;

        switch (evt.type) {
        case EVENT_LOG_MESSAGE:
        case EVENT_SYSTEM_PING:
            log_handle_event(&evt);
            break;
        default:
            break;
        }
    }
}
