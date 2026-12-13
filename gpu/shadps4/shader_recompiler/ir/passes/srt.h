// SPDX-FileCopyrightText: Copyright 2024 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <boost/container/set.hpp>
#include <boost/container/small_vector.hpp>
#include "common/types.h"

namespace Serialization {
struct Archive;
}

namespace Shader {

#if defined(__aarch64__)
// arm64: the walker is bytecode for RunSrtWalker (srt_walker_arm64.cpp), not machine code.
using PFN_SrtWalker = const u8*;
void RunSrtWalker(PFN_SrtWalker walker, const u32* user_data, u32* flat_dst);
inline void CallSrtWalker(PFN_SrtWalker walker, const u32* user_data, u32* flat_dst) {
    RunSrtWalker(walker, user_data, flat_dst);
}
#else
using PFN_SrtWalker = void PS4_SYSV_ABI (*)(const u32* /*user_data*/, u32* /*flat_dst*/);
inline void CallSrtWalker(PFN_SrtWalker walker, const u32* user_data, u32* flat_dst) {
    walker(user_data, flat_dst);
}
#endif
PFN_SrtWalker RegisterWalkerCode(const u8* ptr, size_t size);

struct PersistentSrtInfo {
    // Special case when fetch shader uses step rates.
    struct SrtSharpReservation {
        u32 sgpr_base;
        u32 dword_offset;
        u32 num_dwords;
    };

    PFN_SrtWalker walker_func{};
    size_t walker_func_size{};
    u32 flattened_bufsize_dw = 16; // NumUserDataRegs

    void Serialize(Serialization::Archive& ar) const;
    bool Deserialize(Serialization::Archive& ar);
};

} // namespace Shader
