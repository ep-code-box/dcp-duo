#!/usr/bin/env python3
"""Run the original CUSA10209-1.00 cooking pad readers in an isolated x86 VM.

This is headless original-code input validation, not a playable camp or a real
Android/Box64 integration test. No game data or saves are modified. Requires
Unicorn, the user's external boot.bin, and virtual pads exported by the C hook:

  ai-cooking-tests --export-native-pads /tmp/dcp-native-pads
  python3 tools/cooking_native_probe.py BOOT /tmp/dcp-native-pads [--report OUT.json]

On macOS, the VM's JIT needs an execution environment that permits JIT memory.
"""
import argparse
import json
import struct
from pathlib import Path

from unicorn import Uc, UC_ARCH_X86, UC_MODE_64
from unicorn.x86_const import UC_X86_REG_RAX, UC_X86_REG_RDI, UC_X86_REG_RIP, UC_X86_REG_RSI, UC_X86_REG_RSP

HEADER = 0xbbf410
CODE, PAD, STACK, STOP = 0x44000, 0x20000000, 0x30000000, 0x40000000
READERS = {'held': 0x44340, 'pressed': 0x44490, 'released': 0x445b0}
EXPECTED = {'idle': (0, 0, 0), 'press': (1, 1, 0), 'held': (1, 0, 0),
            'release': (0, 0, 1), 'idle_after': (0, 0, 0)}
ACTION, ENTRY = 0x2a, 0xa0 + 0x2a * 0x30


class NativePad:
    def __init__(self, boot):
        with Path(boot).open('rb') as source:
            source.seek(HEADER + 0x7945c8)
            if source.read(14) != b'DcTreasureBox\0':
                raise ValueError('Expected the external CUSA10209-1.00 boot.bin layout')
            source.seek(HEADER + CODE)
            code = source.read(0x1000)
        for function in READERS.values():
            if code[function - CODE:function - CODE + 6] != bytes.fromhex('55 48 89 e5 41 57'):
                raise ValueError(f'Unexpected original function at {function:#x}')
        self.vm = Uc(UC_ARCH_X86, UC_MODE_64)
        self.vm.mem_map(CODE, 0x1000)
        self.vm.mem_write(CODE, code)
        for address in (PAD, STACK, STOP):
            self.vm.mem_map(address, 0x10000)

    def read(self, pad):
        if len(pad) != 0x920 or pad[0x8dd] != 1 or any(pad[ENTRY + 0x28:ENTRY + 0x30]):
            raise ValueError('Expected the hook\'s isolated virtual pad (modal=1, device source cleared)')
        self.vm.mem_write(PAD, bytes(pad))
        results = []
        for function in READERS.values():
            self.vm.mem_write(STACK + 0x8000, struct.pack('<Q', STOP))
            for register, value in ((UC_X86_REG_RSP, STACK + 0x8000), (UC_X86_REG_RDI, PAD),
                                    (UC_X86_REG_RSI, ACTION)):
                self.vm.reg_write(register, value)
            self.vm.emu_start(function, STOP, timeout=1000000, count=1000)
            if self.vm.reg_read(UC_X86_REG_RIP) != STOP:
                raise RuntimeError(f'Original reader {function:#x} did not return')
            results.append(self.vm.reg_read(UC_X86_REG_RAX) & 255)
        return tuple(results)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('boot', type=Path)
    parser.add_argument('pads', type=Path)
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    native = NativePad(args.boot)
    rows = []
    for phase, expected in EXPECTED.items():
        actual = native.read((args.pads / f'{phase}.pad').read_bytes())
        rows.append({'phase': phase, 'expected': expected, 'actual': actual, 'passed': actual == expected})
        print(f'{phase:12} held/pressed/released={actual} expected={expected}')
    released = bytearray((args.pads / 'release.pad').read_bytes())
    raw = struct.unpack_from('<i', released, ENTRY)[0]
    if not 0 <= raw < 24:
        raise ValueError('Invalid confirm raw button')
    # Negative control: reproduce the old release-field bug and observe the original game reject it.
    wrong = released.copy()
    wrong[0x28 + raw * 5 + 3] = 0
    wrong[0x28 + raw * 5 + 4] = 1
    actual = native.read(wrong)
    rows.append({'phase': 'old_release_bug', 'expected': (0, 0, 0), 'actual': actual,
                 'passed': actual == (0, 0, 0)})
    # The original pressed reader (0x44501) only checks +0x13, whereas held/released
    # also check +0x11. Preserve that real distinction instead of assuming equal gates.
    for field, name in ((0x11, 'disabled'), (0x13, 'blocked')):
        pad = bytearray((args.pads / 'press.pad').read_bytes())
        pad[ENTRY + field] = 1
        actual = native.read(pad)
        expected = (0, 1, 0) if name == 'disabled' else (0, 0, 0)
        rows.append({'phase': name, 'expected': expected, 'actual': actual,
                     'passed': actual == expected})
    report = {'scope': 'Original x86 pad readers with C-hook-generated synthetic camp pads; no camp gameplay',
              'build': 'CUSA10209-1.00', 'rows': rows,
              'checks': len(rows) * len(READERS),
              'failures': sum(a != e for row in rows for a, e in zip(row['actual'], row['expected']))}
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n')
    print(f"Original-code input probe: {report['checks']} checks, {report['failures']} failures")
    return bool(report['failures'])


if __name__ == '__main__':
    raise SystemExit(main())
