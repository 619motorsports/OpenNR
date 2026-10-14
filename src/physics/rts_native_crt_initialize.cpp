#include "rts_native_crt_startup.h"

namespace nr::physics {

// rts.dll 0x10017c2f, 217 bytes (_CRT_INIT); the original returns with twelve stack bytes removed.
std::int32_t __stdcall rts_CRT_INIT(HINSTANCE, std::uint32_t reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        rts_osver = GetVersion();
        if (rts_profile_initialize_heap_1001c732(1) == 0) return 0;
        const auto version = *reinterpret_cast<volatile std::uint32_t*>(&rts_osver);
        const auto minor = reinterpret_cast<volatile std::uint8_t*>(&rts_osver)[1];
        const auto major = version & 0xff;
        *reinterpret_cast<volatile std::uint32_t*>(&rts_osver) >>= 16;
        rts_winmajor = major;
        rts_winminor = minor;
        rts_winver = (major << 8) + minor;
        if (rts_mtinit() == 0) {
            rts_profile_destroy_heap_1001c78f();
            return 0;
        }
        rts_acmdln = GetCommandLineA();
        rts_environment_block = rts_crtGetEnvironmentStringsA();
        rts_ioinit();
        rts_setargv();
        rts_setenvp();
        rts_cinit();
        ++*reinterpret_cast<volatile std::uint32_t*>(&rts_dll_process_attach_count);
    } else if (reason == DLL_PROCESS_DETACH) {
        if (rts_dll_process_attach_count <= 0) return 0;
        --*reinterpret_cast<volatile std::uint32_t*>(&rts_dll_process_attach_count);
        if (rts_exit_in_progress_10058b98 == 0) rts_cexit();
        rts_ioterm();
        rts_mtterm();
        rts_profile_destroy_heap_1001c78f();
    } else if (reason == DLL_THREAD_DETACH) {
        rts_freeptd(nullptr);
    }
    return 1;
}

// rts.dll 0x10018c63, 45 bytes (_cinit). Both actual initializer ranges exclude their end address.
void __cdecl rts_cinit() {
    const auto fp = rts_fp_initialization;
    if (fp != nullptr) fp();
    rts_initterm(rts_crt_initializers, rts_crt_initializers + 4);
    rts_initterm(rts_cpp_initializers, rts_cpp_initializers + 55);
}

// rts.dll 0x10018cb2, 15 bytes (_cexit).
void __cdecl rts_cexit() { rts_doexit(0, 0, 1); }

// rts.dll 0x10021a15, 28 bytes (__initmbctable). The original ignores the real backend result.
void __cdecl rts_initmbctable() {
    if (rts_mbctable_initialized == 0) {
        rts_setmbcp_1002162d(-3);
        rts_mbctable_initialized = 1;
    }
}

}
