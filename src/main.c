#include "log.h"
#include "config.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

int main(void) {
    log_info("%s", g_config.robot_name);
    while (1) {
        log_info("tick");
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
