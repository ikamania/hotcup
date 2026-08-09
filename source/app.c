#include <unistd.h>
#include "animation.h"

void run_app() {
    while(1) {
        clear_terminal();
        display_coffee();

        usleep(10000);
    }
    return;
}
