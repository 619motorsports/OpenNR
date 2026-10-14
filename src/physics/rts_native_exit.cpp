#include "rts_profile_native_error.h"

namespace nr::physics {

// rts.dll 0x10018d75 and 0x10018d7e, 9 bytes each.
void __cdecl rts_lockexit() { rts_profile_lock_1001a7ec(13); }
void __cdecl rts_unlockexit() { rts_profile_unlock_1001a84d(13); }

// rts.dll 0x10018d87, 26 bytes (_initterm).
void __cdecl rts_initterm(RtsTermFunction* begin, RtsTermFunction* end) {
    while (reinterpret_cast<std::uintptr_t>(begin) < reinterpret_cast<std::uintptr_t>(end)) {
        if (*begin != nullptr) {
            (*begin)();
        }
        ++begin;
    }
}

// rts.dll 0x10018cd0, 163 bytes (_doexit).
void __cdecl rts_doexit(std::int32_t code, std::int32_t quick, std::int32_t callable) {
    rts_lockexit();
    if (rts_process_exit_10058b9c == 1) {
        TerminateProcess(GetCurrentProcess(), static_cast<UINT>(code));
    }
    rts_exit_in_progress_10058b98 = 1;
    rts_callable_exit_10058b94 = static_cast<std::uint8_t>(callable);
    if (quick == 0) {
        if (rts_onexit_begin_1005a390 != nullptr) {
            auto cursor = reinterpret_cast<std::uintptr_t>(rts_onexit_end_1005a38c) - 4;
            while (cursor >= reinterpret_cast<std::uintptr_t>(rts_onexit_begin_1005a390)) {
                const auto callback = *reinterpret_cast<RtsTermFunction*>(cursor);
                if (callback != nullptr) {
                    callback();
                }
                cursor -= 4;
            }
        }
        rts_initterm(rts_preterm_1002b0f4, rts_preterm_1002b0f4 + 2);
    }
    rts_initterm(rts_term_1002b100, rts_term_1002b100 + 1);
    if (callable == 0) {
        rts_process_exit_10058b9c = 1;
        ExitProcess(static_cast<UINT>(code));
    }
    rts_unlockexit();
}

// rts.dll 0x10018ca1, 17 bytes (_exit).
void __cdecl rts_exit(std::int32_t code) {
    rts_doexit(code, 1, 0);
}

}
