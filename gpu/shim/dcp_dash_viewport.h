// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <algorithm>

// Image position in viewport coordinates. Small pages stay centered; enlarged pages stay within reach.
struct DcpDashViewport {
    float zoom = 1, x = 0, y = 0;

    void Clamp(float width, float height, float image_width, float image_height) {
        const float w = image_width * zoom, h = image_height * zoom;
        x = w <= width ? (width - w) / 2 : std::clamp(x, width - w, 0.0f);
        y = h <= height ? (height - h) / 2 : std::clamp(y, height - h, 0.0f);
    }

    void Transform(float scale, float focus_x, float focus_y, float pan_x, float pan_y) {
        const float next = std::clamp(zoom * scale, 1.0f, 4.0f);
        const float ratio = next / zoom;
        x = focus_x + (x - focus_x) * ratio + pan_x;
        y = focus_y + (y - focus_y) * ratio + pan_y;
        zoom = next;
    }
};
