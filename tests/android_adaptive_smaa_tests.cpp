#include "../gpu/shim/dcp_adaptive_smaa.h"
#include <cassert>
#include <cstdio>

int main() {
    DcpAdaptiveSmaa controller;
    int64_t now = 1;
    auto run = [&](int n, int us, bool expected) {
        for (int i = 0; i < n; ++i) assert(controller.Suspend(now += us, true) == expected);
    };
    run(61, 16667, false);
    run(1, 90000, false);
    run(60, 16667, false);
    now += 1000000;
    assert(!controller.Suspend(now, true));
    run(15, 33333, false);
    run(16, 33333, true);
    run(80, 18000, true);
    run(160, 16667, true);
    for (int i = 0; i < 45; ++i) controller.Suspend(now += 16667, true);
    run(30, 16667, false);
    for (int i = 0; i < 40; ++i) controller.Suspend(now += 37000, true);
    run(1, 37000, true);
    assert(!controller.Suspend(now += 37000, false));
    run(5, 37000, false);
    puts("Adaptive SMAA timing checks passed");
}
