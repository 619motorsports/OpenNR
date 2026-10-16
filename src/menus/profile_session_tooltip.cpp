#include "profile_workflow.h"
#include "../network/socket_service.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 0061A100..0061A2BB.
__declspec(noinline) std::uint8_t __fastcall preprocess_profile_session_0061a100(void* view, void*, std::uint32_t*) {
    struct Capture {
        void* view; void* handler; void* hit; std::uint32_t* event;
        std::uint32_t x, y, counter, text, raw_flags; std::uint8_t handled;
    }; volatile Capture saved;
    saved.view = view;
    saved.handled = 0;
    auto* base = field<void*>(saved.view, 4);
    saved.handler = field<void*>(saved.view, 0x3D);
    if (!field<std::uint8_t>(base, 0x18) || !saved.handler) return saved.handled;
    if (profile_event_flag_0060e9a0()) field<std::uint32_t>(saved.view, 0x52) = 0;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.event, eax
    }
    auto code = field<std::uint32_t>(saved.event, 0);
    if (code == 0xB0B) {
        if (field<std::uint8_t>(saved.view, 0x5E)) {
            invoke<void>(saved.handler, 8);
            field<std::uint32_t>(saved.view, 0x4E) = 0;
            field<std::uint8_t>(saved.view, 0x5E) = 0;
        }
    } else if (code == 0xB0E) {
        if (field<std::uint32_t>(saved.event, 8)) return saved.handled;
        saved.counter = field<std::uint32_t>(saved.view, 0x52) + 1u;
        field<std::uint32_t>(saved.view, 0x52) = saved.counter;
        auto rate = static_cast<std::uint32_t>(network::task_rate_005f7c50()) * 2u;
        if (static_cast<std::int32_t>(saved.counter) <= static_cast<std::int32_t>(rate)) return saved.handled;
        if (field<std::uint8_t>(saved.view, 0x5E)) return saved.handled;
        saved.hit = field<void*>(saved.view, 0x4E);
        if (!saved.hit || !invoke<std::uint8_t>(saved.handler, 0x14)) return saved.handled;
        // The next packet keeps the callback's actual ECX upper bytes.
        __asm {
            mov ecx, saved.hit
            mov eax, dword ptr [ecx]
            call dword ptr [eax+40h]
            mov saved.text, eax
            mov saved.raw_flags, ecx
            mov eax, saved.view
            mov cl, byte ptr [eax+5Fh]
            mov saved.raw_flags, ecx
        }
        auto* table = field<const volatile std::uintptr_t*>(saved.handler, 0);
        auto y = field<std::uint32_t>(saved.view, 0x5A);
        auto x = field<std::uint32_t>(saved.view, 0x56);
        using Show = void(__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
        reinterpret_cast<Show>(table[1])(saved.handler, saved.text, x, y, saved.raw_flags);
        field<std::uint32_t>(saved.view, 0x52) = 0;
        field<std::uint8_t>(saved.view, 0x5E) = 1;
        field<std::uint8_t>(saved.view, 0x5F) = 0;
    } else if (code == 0xB0C) {
        auto flags = field<std::uint32_t>(saved.event, 0x10);
        __asm {
            mov eax, flags
            mov dword ptr [ebp+8], eax
        }
        if (flags & 1) {
            saved.y = field<std::uint32_t>(saved.event, 8);
            saved.x = field<std::uint32_t>(saved.event, 4);
            auto origin_y = field<std::uint32_t>(saved.view, 0x12);
            auto origin_x = field<std::uint32_t>(saved.view, 0xE);
            field<std::uint32_t>(saved.view, 0x5A) = saved.y;
            field<std::uint32_t>(saved.view, 0x56) = saved.x;
            saved.y -= origin_y;
            saved.x -= origin_x;
            field<std::uint32_t>(saved.view, 0x5A) = saved.y;
            field<std::uint32_t>(saved.view, 0x56) = saved.x;
            saved.hit = hit_profile_tooltip_0061a2c0(saved.view, nullptr, saved.x, saved.y);
            if (saved.hit != field<void*>(saved.view, 0x4E)) {
                if (field<std::uint8_t>(saved.view, 0x5E)) {
                    invoke<void>(saved.handler, 8);
                    field<std::uint8_t>(saved.view, 0x5E) = 0;
                }
                field<std::uint32_t>(saved.view, 0x52) = 0;
                field<void*>(saved.view, 0x4E) = saved.hit;
            }
        }
        __asm {
        movzx eax, byte ptr [ebp+8]
        mov flags, eax
    }
        if (flags & 8) {
            saved.x = field<std::uint32_t>(saved.event, 4);
            saved.y = field<std::uint32_t>(saved.event, 8);
            auto origin_y = field<std::uint32_t>(saved.view, 0x12);
            auto origin_x = field<std::uint32_t>(saved.view, 0xE);
            field<std::uint32_t>(saved.view, 0x5A) = saved.y;
            field<std::uint32_t>(saved.view, 0x56) = saved.x;
            saved.y -= origin_y;
            saved.x -= origin_x;
            field<std::uint32_t>(saved.view, 0x5A) = saved.y;
            field<std::uint32_t>(saved.view, 0x56) = saved.x;
            saved.hit = hit_profile_tooltip_0061a2c0(saved.view, nullptr, saved.x, saved.y);
            if (field<std::uint8_t>(saved.view, 0x5E)) {
                invoke<void>(saved.handler, 8);
                field<std::uint8_t>(saved.view, 0x5E) = 0;
            }
            field<std::uint32_t>(saved.view, 0x52) = 0xFF;
            field<void*>(saved.view, 0x4E) = saved.hit;
            field<std::uint8_t>(saved.view, 0x5F) = 1;
            saved.handled = 1;
        }
        __asm {
        movzx eax, byte ptr [ebp+8]
        mov flags, eax
    }
        if ((flags & 2) && field<std::uint8_t>(saved.view, 0x5E)) {
            invoke<void>(saved.handler, 8);
            field<std::uint8_t>(saved.view, 0x5E) = 0;
        }
    }
    return saved.handled;
}

// NR2003.exe 0061A2C0..0061A326.
__declspec(noinline) void* __fastcall hit_profile_tooltip_0061a2c0(void* view, void*, std::int32_t, std::int32_t) {
    struct Capture { std::uint32_t begin, cursor; void* child; std::int32_t x, y; }; volatile Capture saved;
    auto* list = field<void*>(view, 0x39);
    if (!field<std::uint32_t>(list, 0)) return nullptr;
    saved.begin = field<std::uint32_t>(list, 0xC);
    auto count = field<std::uint32_t>(list, 0);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.x, eax
    }
    saved.cursor = saved.begin + count * 4u;
    do {
        saved.child = *reinterpret_cast<void* volatile*>(saved.cursor - 4u);
        saved.cursor -= 4u;
        if (invoke<std::uint8_t>(saved.child, 0x58)) {
            auto* rectangle = invoke<void*>(saved.child, 0x68);
            if (field<std::int32_t>(rectangle, 0) <= saved.x) {
                __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.y, eax
    }
                if (field<std::int32_t>(rectangle, 4) <= saved.y &&
                    field<std::int32_t>(rectangle, 8) >= saved.x &&
                    field<std::int32_t>(rectangle, 0xC) >= saved.y) {
                    return *reinterpret_cast<void* volatile*>(saved.cursor);
                }
            }
        }
    } while (saved.cursor != saved.begin);
    return nullptr;
}

// NR2003.exe 0060E9A0..0060E9B7. The native tail's ECX is unused by the canonical getter.
__declspec(noinline) std::uint8_t __cdecl profile_event_flag_0060e9a0() {
    if (!get_view_manager_0060ebc0()) return 0;
    get_view_manager_0060ebc0();
    return view_flag_0060ef10();
}
}
