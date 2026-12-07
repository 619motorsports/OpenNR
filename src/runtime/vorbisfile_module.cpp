#ifdef _WIN32
#include "vorbisfile_native.h"
#include <intrin.h>

// Compiler link marker; no game state.
extern "C" { int _fltused = 0; }

namespace vorbisfile_native {
using Initializer = void (__cdecl*)();
using DllCallback = i32 (__stdcall*)(void*, u32, void*);
Initializer initializers_10005000[2]{};
volatile u32 attach_count_10005010{};
volatile u32 fdiv_state_10005014{};
Initializer* volatile onexit_end_10005018{};
Initializer* volatile onexit_begin_1000501c{};
DllCallback volatile raw_callback_10005020{};

extern "C" {
__declspec(dllimport) volatile u32 _adjust_fdiv;
__declspec(dllimport) void __cdecl _initterm(Initializer*, Initializer*);
__declspec(dllimport) i32 __stdcall DisableThreadLibraryCalls(void*);
}

// Native 100033FA..100034A4; three-word stdcall boundary.
extern "C" i32 __stdcall vorbisfile_crt_init_100033fa(void*, u32 reason, void*) {
    if (reason == 0) {
        if (static_cast<i32>(attach_count_10005010) <= 0) return 0;
        attach_count_10005010 = attach_count_10005010 - 1u;
    }
    fdiv_state_10005014 = _adjust_fdiv;
    if (reason == 1) {
        auto* const memory = static_cast<Initializer*>(malloc(128));
        onexit_begin_1000501c = memory;
        if (!memory) return 0;
        *reinterpret_cast<volatile u32*>(memory) &= 0u;
        onexit_end_10005018 = onexit_begin_1000501c;
        _initterm(initializers_10005000, initializers_10005000 + 1);
        attach_count_10005010 = attach_count_10005010 + 1u;
    } else if (reason == 0) {
        auto begin = reinterpret_cast<std::uintptr_t>(onexit_begin_1000501c);
        if (begin != 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(onexit_end_10005018) - 4u;
            while (cursor >= begin) {
                const auto callback = *reinterpret_cast<Initializer const volatile*>(cursor);
                if (callback) {
                    callback();
                    begin = reinterpret_cast<std::uintptr_t>(onexit_begin_1000501c);
                }
                cursor -= 4u;
            }
            free(reinterpret_cast<void*>(begin));
            *reinterpret_cast<volatile u32*>(&onexit_begin_1000501c) &= 0u;
        }
    }
    return 1;
}

// Native 10003548..10003567.
extern "C" i32 __stdcall vorbisfile_dll_main_10003548(void* module, u32 reason, void*) {
    if (reason == 1 && raw_callback_10005020 == nullptr)
        DisableThreadLibraryCalls(module);
    return 1;
}

// Native 100034A5..10003541. The reason home also holds the result.
extern "C" i32 __stdcall vorbisfile_dll_entry_100034a5(void*, u32, void*) {
    auto* const homes = static_cast<volatile u32*>(_AddressOfReturnAddress()) + 1;
    auto* const module = reinterpret_cast<void*>(homes[0]);
    const u32 reason = homes[1];
    auto* const reserved = reinterpret_cast<void*>(homes[2]);
    if (reason == 0) {
        if (attach_count_10005010 == 0) return 0;
    } else if (reason == 1 || reason == 2) {
        const auto before = raw_callback_10005020;
        if (before && before(module, reason, reserved) == 0) return 0;
        if (vorbisfile_crt_init_100033fa(module, reason, reserved) == 0) return 0;
    }
    const i32 result = vorbisfile_dll_main_10003548(module, reason, reserved);
    homes[1] = static_cast<u32>(result);
    if (reason == 1) {
        if (result != 0) return static_cast<i32>(homes[1]);
        vorbisfile_crt_init_100033fa(module, 0, reserved);
    }
    if (reason == 0 || reason == 3) {
        if (vorbisfile_crt_init_100033fa(module, reason, reserved) == 0) homes[1] &= 0u;
        if (homes[1] != 0) {
            const auto after = raw_callback_10005020;
            if (after) homes[1] = static_cast<u32>(after(module, reason, reserved));
        }
    }
    return static_cast<i32>(homes[1]);
}
}
#endif
