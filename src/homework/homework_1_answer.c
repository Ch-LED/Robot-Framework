#include "utils/log.h"
#include "config/config.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

robot_config_t g_config = {
    "my_robot",
    750
};

int main(void) {
    log_info("Welcome to %s's robot", g_config.robot_name);
    while (1) {
        log_info("tick");
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
