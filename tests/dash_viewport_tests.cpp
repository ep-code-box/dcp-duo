#include "../gpu/shim/dcp_dash_viewport.h"
#include <cassert>
#include <cmath>

static bool near(float a, float b) { return std::fabs(a - b) < 0.001f; }

int main() {
    DcpDashViewport v;
    v.Clamp(1000, 700, 500, 700);
    assert(near(v.x, 250) && near(v.y, 0));

    // The page point beneath the fingers must stay beneath them during a pinch.
    const float page_x = (400 - v.x) / v.zoom;
    const float page_y = (300 - v.y) / v.zoom;
    v.Transform(2, 400, 300, 0, 0);
    assert(near(v.x + page_x * v.zoom, 400));
    assert(near(v.y + page_y * v.zoom, 300));

    // While zooming, the midpoint can move as well.
    v.Transform(1, 400, 300, 30, -20);
    assert(near(v.x + page_x * v.zoom, 430));
    assert(near(v.y + page_y * v.zoom, 280));

    // Panning beyond any edge never loses the page; the short axis is centered.
    v.x = -9999;
    v.y = 9999;
    v.Clamp(1000, 700, 500, 700);
    assert(near(v.x, 0) && near(v.y, 0));
    v.Transform(100, 500, 350, 0, 0);
    assert(near(v.zoom, 4));
    v.x = v.y = -9999;
    v.Clamp(1000, 700, 500, 700);
    assert(near(v.x, -1000) && near(v.y, -2100));
    v.Transform(0.001f, 500, 350, 0, 0);
    v.Clamp(1000, 700, 500, 700);
    assert(near(v.zoom, 1) && near(v.x, 250) && near(v.y, 0));

    // A viewport resize retains the zoom but brings the image back into reach.
    v.zoom = 3;
    v.x = v.y = -10000;
    v.Clamp(600, 400, 300, 400);
    assert(near(v.x, -300) && near(v.y, -800));
}
