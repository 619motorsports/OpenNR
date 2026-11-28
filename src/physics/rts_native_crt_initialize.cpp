#include "rts_native_crt_startup.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 10017C2F, 217 bytes. The published version is reloaded after heap setup.
__declspec(noinline) std::int32_t __stdcall rts_CRT_INIT(HINSTANCE, std::uint32_t reason, void*) {
    auto& osver = static_cast<volatile std::uint32_t&>(rts_osver);
    auto& winmajor = static_cast<volatile std::uint32_t&>(rts_winmajor);
    auto& winminor = static_cast<volatile std::uint32_t&>(rts_winminor);
    auto& winver = static_cast<volatile std::uint32_t&>(rts_winver);
    auto& attach_count = static_cast<volatile std::int32_t&>(rts_dll_process_attach_count);
    auto& attach_bits = reinterpret_cast<volatile std::uint32_t&>(attach_count);
    auto& exit_in_progress = static_cast<volatile std::int32_t&>(rts_exit_in_progress_10058b98);

    if (reason == DLL_PROCESS_ATTACH) {
        osver = GetVersion();
        if (rts_profile_initialize_heap_1001c732(1) == 0) return 0;
        const auto version = osver;
        const auto minor = reinterpret_cast<const volatile std::uint8_t*>(&osver)[1];
        osver >>= 16;
        const auto major = version & 0xff;
        winmajor = major;
        winminor = minor;
        winver = (major << 8) + minor;
        if (rts_mtinit() == 0) {
            rts_profile_destroy_heap_1001c78f();
            return 0;
        }
        static_cast<char* volatile&>(rts_acmdln) = GetCommandLineA();
        static_cast<char* volatile&>(rts_environment_block) = rts_crtGetEnvironmentStringsA();
        rts_ioinit();
        rts_setargv();
        rts_setenvp();
        rts_cinit();
        ++attach_bits;
        return 1;
    }
    if (reason == DLL_PROCESS_DETACH) {
        if (attach_count <= 0) return 0;
        --attach_bits;
        if (exit_in_progress == 0) rts_cexit();
        rts_ioterm();
        rts_mtterm();
        rts_profile_destroy_heap_1001c78f();
    } else if (reason == DLL_THREAD_DETACH) {
        rts_freeptd(nullptr);
    }
    return 1;
}

// RTS 10018C63, 45 bytes. The real iterator consumes two formal words per call.
__declspec(noinline) void __cdecl rts_cinit() {
    const auto initialize_fp = static_cast<RtsTermFunction volatile&>(rts_fp_initialization);
    if (initialize_fp != nullptr) initialize_fp();
    rts_initterm(rts_crt_initializers, rts_crt_initializers + 4);
    rts_initterm(rts_cpp_initializers, rts_cpp_initializers + 55);
}

// RTS 10018CB2, 15 bytes. Full cleanup with a callable return.
__declspec(noinline) void __cdecl rts_cexit() {
    rts_doexit(0, 0, 1);
}

// RTS 10021A15, 28 bytes. The real backend result is deliberately ignored.
__declspec(noinline) void __cdecl rts_initmbctable() {
    auto& initialized = static_cast<volatile std::int32_t&>(rts_mbctable_initialized);
    if (initialized == 0) {
        rts_setmbcp_1002162d(-3);
        initialized = 1;
    }
}

// RTS 1001C837, 6 bytes. The genuine default callback returns one.
__declspec(noinline) std::int32_t __stdcall rts_DllMain_1001c837(HINSTANCE, std::uint32_t, void*) {
    return 1;
}

// RTS 10017D08, 157 bytes. Reload the raw hook after CRT teardown.
__declspec(noinline) std::int32_t __stdcall rts_DllMainCRTStartup_10017d08(
    HINSTANCE module, std::uint32_t reason, void* reserved) {
    if (reason == DLL_PROCESS_DETACH &&
        static_cast<volatile std::int32_t&>(rts_dll_process_attach_count) == 0) return 0;

    if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        const auto hook = static_cast<RtsDllEntry volatile&>(rts_raw_dll_main_1005a398);
        if (hook != nullptr && hook(module, reason, reserved) == 0) return 0;
        if (rts_CRT_INIT(module, reason, reserved) == 0) return 0;
    }

    auto result = rts_DllMain_1001c837(module, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH && result == 0) {
        rts_CRT_INIT(module, DLL_PROCESS_DETACH, reserved);
    }
    if (reason == DLL_PROCESS_DETACH || reason == DLL_THREAD_DETACH) {
        if (rts_CRT_INIT(module, reason, reserved) == 0) result = 0;
        if (result != 0) {
            const auto hook = static_cast<RtsDllEntry volatile&>(rts_raw_dll_main_1005a398);
            if (hook != nullptr) result = hook(module, reason, reserved);
        }
    }
    return result;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
