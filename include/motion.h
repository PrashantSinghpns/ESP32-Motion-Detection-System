#pragma once
#include <stdint.h>

class Alert {
    bool active_ = false;
    uint32_t last_ = 0;
public:
    static constexpr uint32_t holdMs = 5000;
    bool update(uint32_t now, bool triggered) {
        if (triggered) {
            last_ = now;
            active_ = true;
        } else if (active_ && now - last_ >= holdMs) {
            active_ = false;
        }
        return active_;
    }
};
