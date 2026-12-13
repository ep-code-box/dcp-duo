// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cstdint>

// Sample only new game images. Ignore isolated hitches, suspend SMAA after
// sustained pressure, and require a longer recovery before restoring it.
class DcpAdaptiveSmaa {
    int64_t last = 0, start = 0;
    unsigned intervals = 0, slow = 0, stable = 0;
    bool suspended = false;

public:
    bool Suspend(int64_t now_us, bool enabled) {
        if (!enabled || !last || now_us <= last || now_us - last > 250000) {
            *this = {};
            if (enabled) start = last = now_us;
            return false;
        }
        last = now_us;
        ++intervals;
        const int64_t elapsed = now_us - start;
        if (elapsed >= 250000) {
            const int64_t frames = int64_t(intervals) * 1000000;
            slow = frames < 53 * elapsed ? slow + 1 : 0;
            stable = frames >= 57 * elapsed ? stable + 1 : 0;
            if (slow >= 2) suspended = true;
            if (stable >= 12) suspended = false;
            intervals = 0;
            start = now_us;
        }
        return suspended;
    }
};
