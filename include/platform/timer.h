/* high resolution timer */
#pragma once

namespace btm::platform {
    void start_timer();
    double get_elapsed_time();
    void stop_timer();
}
