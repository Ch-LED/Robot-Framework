#include "log.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

int main(void) {
    log_info("hello robot");
    while (1) {
        log_info("tick");
        sleep_ms(1000);
    }
    return 0;
}
