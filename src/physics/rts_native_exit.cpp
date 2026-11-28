#include "rts_profile_native_error.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 10018D75/10018D7E, nine bytes each.
__declspec(noinline) void __cdecl rts_lockexit() {
    rts_profile_lock_1001a7ec(13);
}

__declspec(noinline) void __cdecl rts_unlockexit() {
    rts_profile_unlock_1001a84d(13);
}

// RTS 10018D87, 26 bytes. The end home stays live across each callback.
__declspec(noinline) void __cdecl rts_initterm(RtsTermFunction* begin, RtsTermFunction* volatile end) {
    auto cursor = reinterpret_cast<std::uintptr_t>(begin);
    while (cursor < reinterpret_cast<std::uintptr_t>(end)) {
        const auto callback = *reinterpret_cast<RtsTermFunction volatile*>(cursor);
        if (callback != nullptr) callback();
        cursor += sizeof(RtsTermFunction);
    }
}

// RTS 10018CD0, 165 bytes. Only the callable-exit byte is published.
__declspec(noinline) void __cdecl rts_doexit(volatile std::int32_t code,
                                           volatile std::int32_t quick,
                                           volatile std::int32_t callable) {
    auto& process_exit = static_cast<volatile std::int32_t&>(rts_process_exit_10058b9c);
    auto& exit_in_progress = static_cast<volatile std::int32_t&>(rts_exit_in_progress_10058b98);
    auto& callable_exit = static_cast<volatile std::uint8_t&>(rts_callable_exit_10058b94);
    auto* volatile& begin = rts_onexit_begin_1005a390;
    auto* volatile& end = rts_onexit_end_1005a38c;

    rts_lockexit();
    if (process_exit == 1) {
        const auto status = static_cast<UINT>(code);
        TerminateProcess(GetCurrentProcess(), status);
    }
    const bool quick_exit = quick != 0;
    const auto callable_exit_value = callable;
    exit_in_progress = 1;
    callable_exit = static_cast<std::uint8_t>(callable_exit_value);
    if (!quick_exit) {
        const auto first = reinterpret_cast<std::uintptr_t>(begin);
        if (first != 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(end) - sizeof(RtsTermFunction);
            if (cursor >= first) {
                do {
                    const auto callback = *reinterpret_cast<RtsTermFunction volatile*>(cursor);
                    if (callback != nullptr) callback();
                    cursor -= sizeof(RtsTermFunction);
                } while (cursor >= reinterpret_cast<std::uintptr_t>(begin));
            }
        }
        rts_initterm(rts_preterm_1002b0f4, rts_preterm_1002b0f4 + 2);
    }
    rts_initterm(rts_term_1002b100, rts_term_1002b100 + 1);
    if (callable_exit_value != 0) {
        rts_unlockexit();
        return;
    }
    const auto status = static_cast<UINT>(code);
    process_exit = 1;
    // A real API call view keeps the native continuation if an interceptor returns.
    void (WINAPI* volatile exit_process)(UINT) = ExitProcess;
    exit_process(status);
}

// RTS 10018CA1, 17 bytes. Quick, non-callable termination.
__declspec(noinline) void __cdecl rts_exit(std::int32_t code) {
    rts_doexit(code, 1, 0);
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
