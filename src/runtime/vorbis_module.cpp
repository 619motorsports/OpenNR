#ifdef _WIN32
#include "ogg_native.h"
#include <intrin.h>

// Compiler link marker, not an identified native data cell.
extern "C" { int _fltused = 0; }

namespace vorbis_native {
using i32 = std::int32_t;
using u32 = std::uint32_t;
using Initializer = void (__cdecl*)();
using DllCallback = i32 (__stdcall*)(void*, u32, void*);

// Original source bytes at 10013000/10013004 and 100151CC..100151DC are zero.
Initializer initializers_10013000[2]{};
volatile u32 attach_count_100151cc{};
volatile u32 fdiv_state_100151d0{};
Initializer* volatile onexit_end_100151d4{};
Initializer* volatile onexit_begin_100151d8{};
DllCallback volatile raw_callback_100151dc{};

extern "C" {
__declspec(dllimport) volatile u32 _adjust_fdiv;
__declspec(dllimport) void __cdecl _initterm(Initializer*, Initializer*);
__declspec(dllimport) i32 __stdcall DisableThreadLibraryCalls(void*);
}

// Native 10011DA2..10011E4C. RET 12 proves all three stdcall arguments.
extern "C" i32 __stdcall vorbis_crt_init_10011da2(void*, u32 reason, void*) {
    if (reason == 0) {
        if (static_cast<i32>(attach_count_100151cc) <= 0) return 0;
        attach_count_100151cc = attach_count_100151cc - 1u;
    }
    fdiv_state_100151d0 = _adjust_fdiv;
    if (reason == 1) {
        auto* const memory = static_cast<Initializer*>(ogg_native::malloc(128));
        onexit_begin_100151d8 = memory;
        if (!memory) return 0;
        *reinterpret_cast<volatile u32*>(memory) &= 0u;
        onexit_end_100151d4 = onexit_begin_100151d8;
        _initterm(initializers_10013000, initializers_10013000 + 1);
        attach_count_100151cc = attach_count_100151cc + 1u;
    } else if (reason == 0) {
        auto begin = reinterpret_cast<std::uintptr_t>(onexit_begin_100151d8);
        if (begin != 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(onexit_end_100151d4) - 4u;
            while (cursor >= begin) {
                const auto callback = *reinterpret_cast<Initializer const volatile*>(cursor);
                if (callback) {
                    callback();
                    begin = reinterpret_cast<std::uintptr_t>(onexit_begin_100151d8);
                }
                cursor -= 4u;
            }
            ogg_native::free(reinterpret_cast<void*>(begin));
            *reinterpret_cast<volatile u32*>(&onexit_begin_100151d8) &= 0u;
        }
    }
    return 1;
}

// Native 10011EF0..10011F0F. The API result does not affect the return value.
extern "C" i32 __stdcall vorbis_dll_main_10011ef0(void* module, u32 reason, void*) {
    if (reason == 1 && raw_callback_100151dc == nullptr)
        DisableThreadLibraryCalls(module);
    return 1;
}

// Native 10011E4D..10011EE9. Preserve writes to the caller's reason home.
extern "C" i32 __stdcall vorbis_dll_entry_10011e4d(void*, u32, void*) {
    auto* const homes = static_cast<volatile u32*>(_AddressOfReturnAddress()) + 1;
    auto* const module = reinterpret_cast<void*>(homes[0]);
    const u32 reason = homes[1];
    auto* const reserved = reinterpret_cast<void*>(homes[2]);
    if (reason == 0) {
        if (attach_count_100151cc == 0) return 0;
    } else if (reason == 1 || reason == 2) {
        const auto before = raw_callback_100151dc;
        if (before && before(module, reason, reserved) == 0) return 0;
        if (vorbis_crt_init_10011da2(module, reason, reserved) == 0) return 0;
    }
    const i32 result = vorbis_dll_main_10011ef0(module, reason, reserved);
    homes[1] = static_cast<u32>(result);
    if (reason == 1) {
        if (result != 0) return static_cast<i32>(homes[1]);
        vorbis_crt_init_10011da2(module, 0, reserved);
    }
    if (reason == 0 || reason == 3) {
        if (vorbis_crt_init_10011da2(module, reason, reserved) == 0) homes[1] &= 0u;
        if (homes[1] != 0) {
            const auto after = raw_callback_100151dc;
            if (after) homes[1] = static_cast<u32>(after(module, reason, reserved));
        }
    }
    return static_cast<i32>(homes[1]);
}
} // namespace vorbis_native
#endif
