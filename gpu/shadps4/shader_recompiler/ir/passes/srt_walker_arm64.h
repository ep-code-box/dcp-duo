// SPDX-License-Identifier: GPL-2.0-or-later
// arm64 SRT walker bytecode (the x86-64 build generates machine code with Xbyak instead).
#pragma once
#include "common/types.h"

namespace Shader::SrtCode {
constexpr u32 Magic = 0x41545253; // "SRTA"
enum Op : u32 {
    // expressions push one 32-bit value
    UserData = 1, // flat_dst[n]
    Const,        // k
    Add, Sub, Mul, Shl, Shr, And, Or, Xor, Not, UMin, UMax,
    BitFieldUExtract, // value, offset, count
    // statements
    PushPtrImm = 32, // off: base = *(u64*)(base + off*4) & 0xffffffffffff, the old base pushed
    PushPtrDyn,      // pops off
    CopyImm,         // src, dst: flat_dst[dst] = *(u32*)(base + src*4)
    CopyDyn,         // dst; pops src
    PopPtr,
    Ret,
};
} // namespace Shader::SrtCode
