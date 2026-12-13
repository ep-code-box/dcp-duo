# Android arm64 build (Retroid Pocket Duo)

The PC port runs the PS4 game's x86-64 code directly on the host CPU. On Android arm64 that code runs in an embedded
Box64 (v0.4.5-2 + `box64-embed.patch`); everything else (PS4 system libraries, shadPS4 Vulkan renderer, SDL3) is the
same source compiled for arm64.

## Building after the v2 merge

The Duo scripts select `DCP_DUO=ON` for SDL, Box64 and the second display. The upstream Gradle build
uses the default Android native target and its own frontend. Build them in separate directories.
Set `DEPS` to the absolute dcp-android-deps path when working in a linked checkout. Keep the driver
and generated dashboard inputs under build-android locally. Run tools/check-upstream.sh to preview
incoming conflicts before merging. The preview includes uncommitted source files.

## How guest and host meet

- **Guest → host**: imports resolve to Box64 bridges (`dcp_android_host_callable`), which the dynarec calls directly.
  Any other jump from guest code into host code (hook stubs, host function pointers in guest data) is caught by the
  patched Box64 dispatcher (`box64_embed_hostcall`): SysV arguments (rdi..r9, two stack words, xmm0-7, further stack
  words) become AAPCS64 arguments (x0..x7, v0-v7, stack); rax/rdx/xmm0/xmm1 receive x0/x1/v0/v1.
- **Host → guest**: guest code pages are never executable for the host. A host call through a guest function pointer
  faults on its first instruction fetch; `dcp_android_fault` resumes in `dcp_guest_call_trampoline`, which runs the
  function in the thread's Box64 context with the same argument mapping in reverse.
- **Threads**: each guest thread has a Box64 context on its guest stack (`runtime_stack_acquire`); host code runs on
  the pthread's own 2 MiB stack. The guest TCB is the context's GS and FS base.
- **Fibers**: each fiber has a host stack switched by `dcp_fiber_switch` (arm64 callee-saved registers) and its own
  Box64 context; the thread's current context follows the running fiber.
- **Signals**: the port's handler runs first (GPU page tracking, speculative reads, host → guest calls) and passes
  everything else to Box64's handler (its write-protected code pages, guest faults).
- **SRT walkers**: shadPS4 generates x86-64 code for them with Xbyak; on arm64 they are bytecode
  (`srt_program.h`).
- Not covered by the generic argument mapping: functions returning structures larger than 16 bytes, structures over
  16 bytes passed by value, more than eight floating-point arguments.

## Build

1. `../dcp-android-deps/build-deps.sh` (NDK r28, prefix of static libraries + SDL3), Box64 at
   `../dcp-android-deps/box64` (tag v0.4.5-2) with `box64-embed.patch`, configured in `../dcp-android-deps/build-box64e`
   with `-DANDROID=ON -DARM_DYNAREC=ON -DSD8G2=ON -DNOGIT=ON -DBOX64_EMBED=ON`.
2. `android/build-native.sh` → `build-android/libmain.so`.
3. `android/build-apk.sh` → `build-android/dcp-android.apk` (package `dev.dcpsrc.android`).

## Game files

`/sdcard/Android/data/dev.dcpsrc.android/files/`: `app0/`, `image/CUSA10209-1.00/boot.bin` and `content.bin`, `user/`
(dcp.ini, saves), `logs/`. `env.txt` there (NAME=value lines) sets environment variables at start (BOX64_*, DCP_*).
