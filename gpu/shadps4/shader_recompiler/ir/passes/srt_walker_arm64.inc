// arm64 SRT walker generator: included by flatten_extended_userdata_pass.cpp in place of the Xbyak code generator.
// Emits the same program as the x86-64 generator, as bytecode run by RunSrtWalker (srt_walker_arm64.cpp).


static bool EmitSrtExpr(std::vector<u32>& c, PassInfo& pass_info, const IR::Value& value);

static bool EmitSrtOperand(std::vector<u32>& c, PassInfo& pass_info, const IR::Value& value) {
    if (value.IsImmediate()) {
        c.push_back(SrtCode::Const);
        c.push_back(value.U32());
        return true;
    }
    return EmitSrtExpr(c, pass_info, value);
}

static bool EmitSrtExpr(std::vector<u32>& c, PassInfo& pass_info, const IR::Value& value) {
    IR::Inst* inst = value.Inst();
    auto binary = [&](u32 op) {
        ASSERT(!inst->AreAllArgsImmediates());
        if (!EmitSrtOperand(c, pass_info, inst->Arg(0)) || !EmitSrtOperand(c, pass_info, inst->Arg(1)))
            return false;
        c.push_back(op);
        return true;
    };
    switch (inst->GetOpcode()) {
    case IR::Opcode::GetUserData:
        c.push_back(SrtCode::UserData);
        c.push_back(static_cast<u32>(inst->Arg(0).ScalarReg()));
        return true;
    case IR::Opcode::ReadConst:
    case IR::Opcode::ReadConstBuffer:
        if (u16 offset = GetFlatbufOffset(pass_info.DeduplicateInstruction(inst)); offset != 0) {
            c.push_back(SrtCode::UserData);
            c.push_back(offset);
            return true;
        }
        return false;
    case IR::Opcode::IAdd32:
        return binary(SrtCode::Add);
    case IR::Opcode::ISub32:
        return binary(SrtCode::Sub);
    case IR::Opcode::IMul32:
        return binary(SrtCode::Mul);
    case IR::Opcode::ShiftLeftLogical32:
        return binary(SrtCode::Shl);
    case IR::Opcode::ShiftRightLogical32:
        return binary(SrtCode::Shr);
    case IR::Opcode::BitwiseAnd32:
        return binary(SrtCode::And);
    case IR::Opcode::BitwiseOr32:
        return binary(SrtCode::Or);
    case IR::Opcode::BitwiseXor32:
        return binary(SrtCode::Xor);
    case IR::Opcode::UMin32:
        return binary(SrtCode::UMin);
    case IR::Opcode::UMax32:
        return binary(SrtCode::UMax);
    case IR::Opcode::BitwiseNot32:
        if (!EmitSrtOperand(c, pass_info, inst->Arg(0)))
            return false;
        c.push_back(SrtCode::Not);
        return true;
    case IR::Opcode::BitFieldUExtract:
        if (!EmitSrtOperand(c, pass_info, inst->Arg(0)) || !EmitSrtOperand(c, pass_info, inst->Arg(1)) ||
            !EmitSrtOperand(c, pass_info, inst->Arg(2)))
            return false;
        c.push_back(SrtCode::BitFieldUExtract);
        return true;
    default:
        LOG_ERROR(Render_Recompiler, "Unexpected instruction for offset computation, {}",
                  magic_enum::enum_name(inst->GetOpcode()));
        return false;
    }
}

static void VisitPointer(const IR::Value& off_dw, IR::Inst* subtree, PassInfo& pass_info,
                         std::vector<u32>& c) {
    if (subtree->GetOpcode() == IR::Opcode::ReadConst && subtree->Flags<u16>() == 0 ||
        subtree->GetOpcode() == IR::Opcode::ReadConstBuffer &&
            subtree->Flags<IR::BufferInstInfo>().flatbuf_off_dw == 0) {
        return;
    }
    const size_t mark = c.size();
    if (off_dw.IsImmediate()) {
        c.push_back(SrtCode::PushPtrImm);
        c.push_back(off_dw.U32());
    } else if (EmitSrtExpr(c, pass_info, off_dw)) {
        c.push_back(SrtCode::PushPtrDyn);
    } else {
        c.resize(mark);
        LOG_ERROR(Render_Recompiler, "Failed to compute offset for SRT walker");
        return;
    }
    PassInfo::PtrUserList* use_list = pass_info.GetUsesAsPointer(subtree);
    ASSERT(use_list);
    for (auto [src_off_dw, use] : *use_list) {
        if (src_off_dw.IsImmediate()) {
            c.push_back(SrtCode::CopyImm);
            c.push_back(src_off_dw.U32());
            c.push_back(pass_info.dst_off_dw);
        } else {
            const size_t src_mark = c.size();
            if (!EmitSrtExpr(c, pass_info, src_off_dw)) {
                c.resize(src_mark);
                LOG_ERROR(Render_Recompiler, "Failed to compute offset for SRT walker");
                continue;
            }
            c.push_back(SrtCode::CopyDyn);
            c.push_back(pass_info.dst_off_dw);
        }
        SetFlatbufOffset(use, pass_info.dst_off_dw);
        pass_info.dst_off_dw++;
    }
    for (const auto [src_off_dw, use] : *use_list) {
        if (pass_info.GetUsesAsPointer(use)) {
            VisitPointer(src_off_dw, use, pass_info, c);
        }
    }
    c.push_back(SrtCode::PopPtr);
}

static void GenerateSrtProgram(Info& info, PassInfo& pass_info) {
    if (pass_info.srt_roots.empty()) {
        return;
    }
    std::vector<u32> c{SrtCode::Magic};
    pass_info.dst_off_dw = NUM_USER_DATA_REGS;
    ASSERT(pass_info.dst_off_dw == info.srt_info.flattened_bufsize_dw);
    for (const auto& [sgpr_base, root] : pass_info.srt_roots) {
        VisitPointer(IR::Value(static_cast<u32>(sgpr_base)), root, pass_info, c);
    }
    c.push_back(SrtCode::Ret);
    const size_t bytes = c.size() * sizeof(u32);
    info.srt_info.walker_func = RegisterWalkerCode(reinterpret_cast<const u8*>(c.data()), bytes);
    info.srt_info.walker_func_size = bytes;
    info.srt_info.flattened_bufsize_dw = pass_info.dst_off_dw;
}
