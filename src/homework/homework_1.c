#include "utils/log.h"
#include "config/config.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

// TODO: change robot_name to your own name, and tick_interval_ms to 750.
robot_config_t g_config = {
    "TODO_robot",
    1000
};

int main(void) {
    // TODO: change the startup message to "Welcome to %s's robot".
    log_info("%s", g_config.robot_name);
    while (1) {
        log_info("tick");
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
