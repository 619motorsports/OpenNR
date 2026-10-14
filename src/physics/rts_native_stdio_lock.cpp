#include "rts_native_stdio.h"

namespace nr::physics {

// rts.dll 0x1001a430, 47 bytes. The upper bound is the last record start, not its end.
void __cdecl rts_lock_file(RtsFile* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(rts_iob_1002c860);
    if (address >= first && address <= first + 19 * 32) {
        rts_profile_lock_1001a7ec(static_cast<std::int32_t>(address - first) / 32 + 28);
    } else {
        EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + 32));
    }
}

// rts.dll 0x1001a482, 47 bytes.
void __cdecl rts_unlock_file(RtsFile* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(rts_iob_1002c860);
    if (address >= first && address <= first + 19 * 32) {
        rts_profile_unlock_1001a84d(static_cast<std::int32_t>(address - first) / 32 + 28);
    } else {
        LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + 32));
    }
}

// rts.dll 0x1001a45f, 35 bytes. Preserve the original signed comparison.
void __cdecl rts_lock_file_index(std::int32_t index, RtsFile* stream) {
    if (index < 20) rts_profile_lock_1001a7ec(index + 28);
    else EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(stream) + 32));
}

// rts.dll 0x1001a4b1, 35 bytes.
void __cdecl rts_unlock_file_index(std::int32_t index, RtsFile* stream) {
    if (index < 20) rts_profile_unlock_1001a84d(index + 28);
    else LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(stream) + 32));
}

}
