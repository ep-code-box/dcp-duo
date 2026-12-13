#!/usr/bin/env python3
"""Execute the original held cursor/device mover (HK 1.00) with controlled device fixtures.

Shows why virtual pad injection alone cannot isolate cooking: the held mover
reads the global physical device, not the pad returned by the cursor's pad getter.
Original movement code executes in the VM; global input/config/render getters are
fixture bindings. Does not execute Box64 or a complete camp. JIT permission needed.
Usage: python3 tools/cooking_motion_native_probe.py BOOT PAD_EXPORT_DIR --report OUT.json
"""
import argparse
import json
import math
import struct
from pathlib import Path

from dungeon_native_probe import DungeonVM


class MotionVM(DungeonVM):
    def __init__(self, boot):
        super().__init__(boot)
        self.pad = self.alloc(0x1000)
        self.device_root = self.alloc(0x1000)
        self.device = self.alloc(0x1000)
        self.render_root = self.alloc(0x1000)
        self.view = self.alloc(0x1000)
        self.physical_reads = 0
        self.qword(self.device_root + 0x110, self.device_root)
        self.qword(self.render_root + 0x40, self.view)
        self.vm.mem_write(self.view + 0x3c, struct.pack('<2f', 1920, 1080))
        vt = self.alloc(0x1000)
        self.qword(self.controller, vt)
        self.qword(self.controller + 0x1f0, self.manager)
        for slot, value in ((0x7b0, self.pad), (0x1c8, 11)):
            function = self.alloc(0x1000)
            self.vm.mem_write(function, b'\x48\xb8' + struct.pack('<Q', value) + b'\xc3')
            self.qword(vt + slot, function)
        self.qword(vt + 0xd0, 0x44f080)
        self.qword(vt + 0xd8, 0x44f080)

    def observe_boundary(self, vm, address, size, unused):
        if address == 0x7c980:
            self.finish_boundary(self.device_root)
        elif address == 0x45260:
            self.physical_reads += 1
            self.finish_boundary(self.device)
        elif address in (0x81220, 0x8bc50):
            self.finish_boundary(self.device_root)
        elif address == 0x8baa0:
            self.finish_boundary(1)  # Physical absolute-pointer mode.
        elif address == 0x566900:
            self.finish_boundary(self.render_root)
        else:
            super().observe_boundary(vm, address, size, unused)

    def move(self, pad, active):
        self.vm.mem_write(self.pad, pad)
        self.byte(self.device, active)
        self.vm.mem_write(self.device + 0xc, struct.pack('<2f', 1500, 700))
        self.vm.mem_write(self.controller + 0xabc, struct.pack('<2f', -732.75, -50.25))
        self.physical_reads = 0
        self.call(0x3998d0, self.controller)
        return struct.unpack('<2f', self.vm.mem_read(self.controller + 0xabc, 8))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('boot', type=Path)
    parser.add_argument('pads', type=Path)
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    vm = MotionVM(args.boot)
    original = (-732.75, -50.25)
    idle = (args.pads / 'idle.pad').read_bytes()
    held = (args.pads / 'held.pad').read_bytes()
    rows = []
    point = vm.move(held, 0)
    rows.append({'name': 'inactive physical device preserves the anchored point', 'passed': point == original})
    point_idle = vm.move(idle, 1)
    rows.append({'name': 'idle virtual pad does not stop physical point overwrite',
                 'passed': all(map(math.isfinite, point_idle)) and point_idle != original})
    rows.append({'name': 'original held movement reads the global physical device', 'passed': vm.physical_reads == 1})
    point_held = vm.move(held, 1)
    rows.append({'name': 'held virtual pad does not stop physical point overwrite',
                 'passed': all(map(math.isfinite, point_held)) and point_held != original})
    rows.append({'name': 'global movement result is independent of virtual button state',
                 'passed': point_idle == point_held})
    report = {'scope': 'Original held movement with controlled global device/config/render bindings; '
                       'the production hook skip/ownership logic is tested separately by host C tests. '
                       'No camp gameplay or Android/Box64 verification.',
              'build': 'CUSA10209-1.00', 'checks': len(rows),
              'failures': sum(not row['passed'] for row in rows), 'rows': rows,
              'original_point': original, 'after_physical_move': point_held}
    for row in rows:
        print(('PASS ' if row['passed'] else 'FAIL ') + row['name'])
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + '\n')
    return bool(report['failures'])


if __name__ == '__main__':
    raise SystemExit(main())
