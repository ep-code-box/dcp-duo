#!/usr/bin/env python3
"""Headless original-code door/chest click probes for CUSA10209-1.00.

Runs original callbacks, context getters, thief lookup, action-registry lookup,
cursor-active and event-readiness code in an isolated x86 VM. The thief AI entry
is a request-observation boundary; movement, unlocking, rendering, Box64 and real
pad delivery are outside this probe. Fixture memory is synthetic. No game save
or device is modified; the original executable stays outside the repository.

python3 tools/dungeon_native_probe.py BOOT [--report /tmp/dungeon-native.json]
Requires Python Unicorn and permission for JIT memory on macOS.
"""
import argparse
import json
import struct
from pathlib import Path

from unicorn import Uc, UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_64
from unicorn.x86_const import UC_X86_REG_RAX, UC_X86_REG_RDI, UC_X86_REG_RDX, UC_X86_REG_RIP, UC_X86_REG_RSI, UC_X86_REG_RSP

HEADER = 0xbbf410
HEAP, STACK, STOP = 0x20000000, 0x30000000, 0x40000000


class DungeonVM:
    def __init__(self, boot):
        with Path(boot).open('rb') as source:
            source.seek(HEADER)
            code = source.read(0xc00000)
        if code[0x7945c8:0x7945c8 + 14] != b'DcTreasureBox\0':
            raise ValueError('Expected CUSA10209-1.00 boot.bin')
        contracts = ((0xb87ec0 + 0x40, 0x3e1e70), (0xbd5150 + 0x40, 0x453d10),
                     (0xbd4c10 + 0xd8, 0x44f080))
        for at, expected in contracts:
            if struct.unpack_from('<Q', code, at)[0] != expected:
                raise ValueError(f'Unexpected original callback at {at:#x}')
        self.vm = Uc(UC_ARCH_X86, UC_MODE_64)
        self.vm.mem_map(0, 0xc00000)
        self.vm.mem_write(0, code)
        self.vm.mem_map(HEAP, 0x100000)
        self.vm.mem_map(STACK, 0x10000)
        self.vm.mem_map(STOP, 0x1000)
        self.trace = []
        self.vm.hook_add(UC_HOOK_CODE, self.observe_boundary)
        self.offset = 0
        self.box = self.alloc(0x4000)
        self.event = self.alloc(0x1000)
        self.game = self.alloc(0x1000)
        self.party = self.alloc(0x1000)
        self.world = self.alloc(0x1000)
        self.manager = self.alloc(0x1000)
        self.npcs = self.alloc(0x1000)
        self.thief = self.alloc(0x1000)
        self.thief_ai = self.alloc(0x1000)
        self.cursor = self.alloc(0x1000)
        self.controller = self.alloc(0x1000)
        self.party_vtable = self.alloc(0x1000)
        self.actions = self.alloc(0x1000)
        self.qword(self.box, 0xb86a70)
        self.qword(self.box + 0x430, 0xb87ec0)
        self.qword(self.box + 0x998, self.world)
        self.qword(self.box + 0x38c0, 0xb87fd8)
        self.byte(self.box + 0x103, 1)
        self.byte(self.box + 0x38e1, 3)
        self.qword(self.event, 0xbd4c10)
        self.qword(self.event + 0xf0, 0xbd5150)
        self.qword(self.event + 0x1f0, self.manager)
        self.qword(self.event + 0x340, 0xbd5228)
        self.byte(self.event + 0x361, 3)
        self.qword(self.world + 0x20, self.game)
        self.qword(self.manager + 0x4e0, self.game)
        self.qword(self.game + 0x80, self.party)
        self.qword(self.game + 0x90, self.npcs)
        self.qword(self.game + 0xb8, self.manager)
        self.qword(self.party, self.party_vtable)
        self.qword(self.party + 0x1f0, self.manager)
        # Context getter is original code; only its virtual slot binding is fixture data.
        self.qword(self.party_vtable + 0xd0, 0x44f080)
        self.qword(self.npcs + 0xc0, self.thief)
        self.qword(self.thief + 0x9b8, self.thief_ai)
        self.dword(self.thief_ai + 0xac8, -1)
        self.qword(self.controller + 0x1e0, self.cursor)
        self.qword(self.actions, self.box + 0x38c0)
        self.qword(self.actions + 8, self.event + 0x340)
        self.qword(self.manager + 0x448, self.actions)
        self.qword(self.manager + 0x450, self.actions + 16)

    def alloc(self, size):
        result = HEAP + self.offset
        self.offset += (size + 4095) & ~4095
        return result

    def byte(self, at, value):
        self.vm.mem_write(at, bytes([value & 255]))

    def dword(self, at, value):
        self.vm.mem_write(at, struct.pack('<I', value & 0xffffffff))

    def qword(self, at, value):
        self.vm.mem_write(at, struct.pack('<Q', value))

    def finish_boundary(self, result=0):
        stack = self.vm.reg_read(UC_X86_REG_RSP)
        address = struct.unpack('<Q', self.vm.mem_read(stack, 8))[0]
        self.vm.reg_write(UC_X86_REG_RAX, result)
        self.vm.reg_write(UC_X86_REG_RSP, stack + 8)
        self.vm.reg_write(UC_X86_REG_RIP, address)

    def observe_boundary(self, vm, address, size, unused):
        if address == 0x3d16f0:
            self.trace.append({'boundary': 'thief_request_entry',
                               'ai': vm.reg_read(UC_X86_REG_RDI),
                               'record': vm.reg_read(UC_X86_REG_RSI),
                               'flag': vm.reg_read(UC_X86_REG_RDX) & 255})
            self.finish_boundary()
        elif address == 0x40760:
            self.trace.append({'boundary': 'event_click_notice'})
            self.finish_boundary()
        elif address == 0x43c980:
            # Keep fixture game mode outside the optional UI notification branch.
            self.finish_boundary(0)

    def call(self, function, this, second=0):
        self.trace = []
        self.qword(STACK + 0x8000, STOP)
        for reg, value in ((UC_X86_REG_RSP, STACK + 0x8000), (UC_X86_REG_RDI, this),
                           (UC_X86_REG_RSI, second), (UC_X86_REG_RDX, 0)):
            self.vm.reg_write(reg, value)
        self.vm.emu_start(function, STOP, timeout=1000000, count=10000)
        if self.vm.reg_read(UC_X86_REG_RIP) != STOP:
            raise RuntimeError(f'Original function {function:#x} did not return')
        return self.vm.reg_read(UC_X86_REG_RAX)

    def click(self, interface):
        vtable = struct.unpack('<Q', self.vm.mem_read(interface, 8))[0]
        function = struct.unpack('<Q', self.vm.mem_read(vtable + 0x40, 8))[0]
        self.call(function, interface)
        return [row for row in self.trace if row['boundary'] == 'thief_request_entry']


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('boot', type=Path)
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    vm = DungeonVM(args.boot)
    rows = []

    def check(name, actual, expected):
        passed = actual == expected
        rows.append({'name': name, 'actual': actual, 'expected': expected, 'passed': passed})
        print(f"{'PASS' if passed else 'FAIL'} {name}")

    for index, expected in ((-1, 0), (0, vm.box + 0x38c0), (1, vm.event + 0x340), (2, 0)):
        check(f'original registered-action lookup {index}', vm.call(0x448820, vm.manager, index), expected)
    for active in (0, 1):
        vm.byte(vm.cursor + 0x1bb, active)
        check(f'original cursor active={active}', vm.call(0x39a450, vm.controller) & 255, active)
    vm.qword(vm.controller + 0x1e0, 0)
    check('original cursor missing', vm.call(0x39a450, vm.controller) & 255, 0)

    box_request = [{'boundary': 'thief_request_entry', 'ai': vm.thief_ai,
                    'record': vm.box + 0x38c0, 'flag': 0}]
    check('chest click reaches original thief request entry', vm.click(vm.box + 0x430), box_request)
    vm.byte(vm.box + 0x103, 0)
    check('inactive chest sends no request', vm.click(vm.box + 0x430), [])
    vm.byte(vm.box + 0x103, 1)
    vm.dword(vm.box + 0x7b8, 5)
    check('native excluded chest subtype sends no request', vm.click(vm.box + 0x430), [])
    vm.dword(vm.box + 0x7b8, 0)
    vm.qword(vm.npcs + 0xc0, 0)
    check('chest with no thief sends no request', vm.click(vm.box + 0x430), [])
    vm.qword(vm.npcs + 0xc0, vm.thief)
    door_request = [{'boundary': 'thief_request_entry', 'ai': vm.thief_ai,
                     'record': vm.event + 0x340, 'flag': 0}]
    for state in (0, 1, 2, 3):
        vm.byte(vm.event + 0x5c, state)
        check(f'event click state={state} reaches thief request entry', vm.click(vm.event + 0xf0), door_request)
    vm.byte(vm.event + 0x361, 2)
    check('event request-disabled flag blocks thief request', vm.click(vm.event + 0xf0), [])
    for flags in (0, 1, 2, 3):
        vm.byte(vm.event + 0x361, flags)
        check(f'original event readiness flags={flags}', vm.call(0x79ed0, vm.event + 0x340, vm.game) & 255,
              int(flags == 3))
    vm.byte(vm.event + 0x361, 3)
    vm.dword(vm.thief_ai + 0xac8, 7)
    check('original readiness rejects busy thief', vm.call(0x79ed0, vm.event + 0x340, vm.game) & 255, 0)
    vm.dword(vm.thief_ai + 0xac8, -1)
    vm.qword(vm.npcs + 0xc0, 0)
    check('original readiness rejects missing thief', vm.call(0x79ed0, vm.event + 0x340, vm.game) & 255, 0)
    check('event with no thief sends no request', vm.click(vm.event + 0xf0), [])
    report = {'scope': 'Synthetic memory; original click/getter/registry/readiness code. '
                       'Thief AI entry, click notice and optional UI-mode notification are observation boundaries. '
                       'No movement, opening, rendering, live Android input, or Box64 verification.',
              'build': 'CUSA10209-1.00', 'checks': len(rows),
              'failures': sum(not row['passed'] for row in rows), 'rows': rows}
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n')
    print(f"Original-code dungeon probe: {report['checks']} checks, {report['failures']} failures")
    return bool(report['failures'])


if __name__ == '__main__':
    raise SystemExit(main())
