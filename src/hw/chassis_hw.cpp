#include "utils/log.h"
#include "chassis_hw.h"

void chassis_hw_set_twist(float vx, float vy, float wz) {
    log_info("simulate motor: vx=%.2f vy=%.2f wz=%.2f", vx, vy, wz);
}
