#include "utils/log.h"
#include "gimbal_hw.h"

void gimbal_hw_set_angle(float yaw, float pitch) {
    log_info("simulate gimbal: yaw=%.2f pitch=%.2f", yaw, pitch);
}
