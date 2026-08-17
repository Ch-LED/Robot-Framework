#ifndef EVENT_H
#define EVENT_H

typedef enum {
    EVENT_NONE,
    EVENT_LOG_MESSAGE,
    EVENT_SYSTEM_PING,
    EVENT_CHASSIS_SET_TWIST,
    EVENT_CHASSIS_STOP,
    EVENT_GIMBAL_TARGET_FOUND,
    EVENT_GIMBAL_TARGET_LOST,
    EVENT_GIMBAL_RETURN_DONE,
    EVENT_SHOOTER_FIRE,
    EVENT_SHOOTER_JAM,
    EVENT_SHOOTER_CLEAR,
    EVENT_ESTOP,
} event_type_t;

typedef struct {
    event_type_t type;
    char data[64];
    float vx;
    float vy;
    float wz;
} event_t;

typedef void (*event_handler_t)(event_t *evt);

void event_subscribe(event_type_t type, event_handler_t handler);
void event_publish(event_t *evt);
void event_process(void);

#endif
