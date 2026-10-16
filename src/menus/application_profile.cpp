#include "application_profile.h"

namespace nr2003::menus {
using pump_detail::field;
using Query = std::uint32_t(__thiscall*)(void*);
using Cache = void*(__thiscall*)(void*);

// NR2003.exe 005FAE60..005FAE6A.
__declspec(noinline) void __fastcall dispose_application_profile_005fae60(void* view, void*) {
    field<void* const*>(view, 0) = application_profile_table_006f8db8;
    unload_application_profile_005fae70(view, nullptr);
}

// NR2003.exe 005FAE70..005FAE8D.
__declspec(noinline) void __fastcall unload_application_profile_005fae70(void* view, void*) {
    struct Capture { void* view; void* cache; }; volatile Capture saved;
    saved.view = view;
    if (field<std::uint8_t>(saved.view, 0x31)) {
        auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
        saved.cache = reinterpret_cast<Cache>(table[0x68 / 4])(saved.view);
        unload_profile_cache_005fc720(saved.cache);
    }
    field<std::uint8_t>(saved.view, 0x31) = 0;
}

// NR2003.exe 005FAE90..005FAEB4.
__declspec(noinline) std::uint8_t __fastcall load_application_profile_005fae90(void* view, void*) {
    struct Capture { void* view; void* cache; }; volatile Capture saved;
    saved.view = view;
    if (!field<std::uint8_t>(saved.view, 0x31)) {
        auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
        saved.cache = reinterpret_cast<Cache>(table[0x68 / 4])(saved.view);
        if (load_profile_cache_005fc5a0(saved.cache)) field<std::uint8_t>(saved.view, 0x31) = 1;
    }
    return field<std::uint8_t>(saved.view, 0x31);
}

// NR2003.exe 005FAEC0..005FAF12.
__declspec(noinline) std::uint32_t __fastcall prepare_application_profile_005faec0(void* view, void*) {
    struct Capture { void* view; void* cache; }; volatile Capture saved;
    saved.view = view;
    if (!load_application_profile_005fae90(saved.view, nullptr)) return 0;
    auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
    saved.cache = reinterpret_cast<Cache>(table[0x68 / 4])(saved.view);
    if (field<std::uint8_t>(saved.view, 0x30)) {
        run_profile_session_00619d50(saved.cache);
        return 1;
    }
    if (!field<void*>(saved.view, 0x20)) {
        auto* resource = create_profile_session_00619cf0(saved.cache);
        field<void*>(saved.view, 0x20) = resource;
        if (!resource) return 0;
    } else {
        activate_application_view_005fb070();
    }
    return 1;
}

// NR2003.exe 005FAF20..005FAF4E.
__declspec(noinline) std::uint32_t __fastcall finish_application_profile_005faf20(void* view, void*) {
    struct Capture { void* view; void* resource; }; volatile Capture saved;
    saved.view = view;
    if (!field<std::uint8_t>(saved.view, 0x30)) {
        saved.resource = field<void*>(saved.view, 0x20);
        if (saved.resource) {
            release_view_resource_0060eb30(saved.resource);
            field<void*>(saved.view, 0x20) = nullptr;
        }
    }
    unload_application_profile_005fae70(saved.view, nullptr);
    return 1;
}

// NR2003.exe 005FAF50..005FAF9B.
__declspec(noinline) std::uint32_t __fastcall run_application_profile_005faf50(void* view, void*) {
    struct Capture { void* view; void* active; }; volatile Capture saved;
    saved.view = view;
    auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
    if (reinterpret_cast<Query>(table[0x58 / 4])(saved.view) != 1) pump_detail::invoke(saved.view, 0x4C);
    if (!field<std::uint8_t>(saved.view, 0x30)) {
        clear_profile_input_005d0050();
        run_view_manager_0060e910();
    }
    saved.active = *application_view_00f727b0;
    if (!saved.active || !field<std::uint8_t>(saved.active, 0x30) ||
        *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4)) pump_detail::invoke(saved.view, 0x5C);
    return 1;
}

// NR2003.exe 005FB380..005FB39C.
__declspec(noinline) void* __fastcall initialize_application_profile_005fb380(void* view, void*, std::uint32_t flags) {
    auto mode = static_cast<std::uint8_t>(flags);
    field<void* const*>(view, 0) = application_profile_table_006f8db8;
    field<std::uint32_t>(view, 0x20) = 0;
    field<std::uint8_t>(view, 0x32) = 0;
    field<std::uint8_t>(view, 0x30) = mode;
    field<std::uint32_t>(view, 0x28) = 0;
    return view;
}

// NR2003.exe 005FB750..005FB771.
__declspec(noinline) void* __fastcall destroy_application_profile_005fb750(void* view, void*, std::uint32_t) {
    struct Capture { void* view; std::uint32_t flags; }; volatile Capture saved;
    saved.view = view;
    dispose_application_profile_005fae60(saved.view, nullptr);
    __asm {
        movzx eax, byte ptr [ebp+8]
        mov saved.flags, eax
    }
    if ((saved.flags & 1) && saved.view) mem_free_005cfccc(saved.view);
    return saved.view;
}
}
