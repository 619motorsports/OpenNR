#include "layout_bitmap_observer.h"
#include "layout_multiline_events.h"
#include "layout_control_state.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

// Main 0061AF40..0061B0EA. The event home becomes the live flag word after coordinate filtering.
__declspec(noinline) std::uint32_t __fastcall dispatch_bitmap_observer_0061af40(void* control, void*, const std::uint32_t*) {
    struct Capture { void* control; void* event; volatile std::uint32_t* flags; std::uint32_t x, y, scale; void* child; }; volatile Capture saved;
    saved.control = control;
    __asm {
        mov eax, [ebp+8]
        mov saved.event, eax
        lea eax, [ebp+8]
        mov saved.flags, eax
    }
    const auto kind = field<std::uint32_t>(saved.event, 0);
    if (kind == 0xB0C) {
        saved.child = field<void*>(saved.control, 0x12);
        const auto event_y = field<std::uint32_t>(saved.event, 8);
        const auto child_y = field<std::uint32_t>(saved.child, 0xC);
        saved.scale = field<std::uint32_t>(saved.control, 0x1C6);
        // Native signed division follows wrapping coordinate subtraction.
        auto y = static_cast<std::int32_t>(event_y - child_y) / static_cast<std::int32_t>(saved.scale);
        const auto child_x = field<std::uint32_t>(saved.child, 8);
        auto filter = field<std::uint32_t(__cdecl*)(volatile std::uint32_t*)>(saved.control, 0x1BA);
        volatile std::uint32_t point[2];
        point[1] = static_cast<std::uint32_t>(y);
        point[0] = static_cast<std::int32_t>(field<std::uint32_t>(saved.event, 4) - child_x) / static_cast<std::int32_t>(saved.scale);
        if (filter) filter(point);
        saved.y = point[1];
        saved.x = point[0];
        saved.flags[0] = field<std::uint32_t>(saved.event, 0x10);
        const std::uint32_t masks[] = {2, 4, 8, 16};
        const std::uint32_t slots[] = {0x10, 0x18, 0x14, 0x1C};
        for (std::uint32_t index = 0; index != 4; ++index) {
            if (saved.flags[0] & masks[index]) {
                auto* observer = field<void*>(saved.control, 0x1AD);
                if (observer) {
                    auto* table = field<const volatile std::uintptr_t*>(observer, 0);
                    const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, void*)>(table[slots[index] / 4])(observer, saved.x, saved.y, saved.control);
                    if (static_cast<std::uint8_t>(result)) {
                        auto* current = field<const volatile std::uintptr_t*>(saved.control, 0);
                        reinterpret_cast<void(__thiscall*)(void*)>(current[0x70 / 4])(saved.control);
                    }
                }
            }
        }
        if (saved.flags[0] & 1u) {
            auto* observer = field<void*>(saved.control, 0x1AD);
            if (observer && field<std::uint8_t>(saved.control, 0x1CA)) {
                auto* table = field<const volatile std::uintptr_t*>(observer, 0);
                const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, void*)>(table[8])(observer, saved.x, saved.y, saved.control);
                if (static_cast<std::uint8_t>(result)) {
                    auto* current = field<const volatile std::uintptr_t*>(saved.control, 0);
                    reinterpret_cast<void(__thiscall*)(void*)>(current[0x70 / 4])(saved.control);
                }
                field<std::uint8_t>(saved.control, 0x1CA) = 0;
            }
        }
        return 0xF00D;
    }
    if (kind == 0xB0B) {
        auto handler = field<std::uint32_t(__cdecl*)(std::uint32_t)>(saved.control, 0x1BE);
        if (handler && static_cast<std::uint8_t>(handler(field<std::uint32_t>(saved.event, 4)))) return 0xF00D;
    } else if (kind == 0xB0E) {
        auto* observer = field<void*>(saved.control, 0x1AD);
        if (observer && field<std::uint32_t>(saved.control, 0x1B1)) {
            auto* table = field<const volatile std::uintptr_t*>(observer, 0);
            const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, void*)>(table[3])(observer, saved.control);
            if (static_cast<std::uint8_t>(result)) {
                auto* current = field<const volatile std::uintptr_t*>(saved.control, 0);
                reinterpret_cast<void(__thiscall*)(void*)>(current[0x70 / 4])(saved.control);
            }
            return 0xF00D;
        }
    }
    return 0xF00E;
}

// These interfaces retain public arguments, partial EAX, and actual tail calls.
__declspec(naked) std::uint32_t __fastcall set_bitmap_observer_0061aee0(void*, void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov ecx, [esi+1ADh]
        test ecx, ecx
        je store_observer
        mov eax, [ecx]
        push esi
        call dword ptr [eax+8]
    store_observer:
        mov ecx, [esp+8]
        test ecx, ecx
        mov [esi+1ADh], ecx
        je check_active
        mov edx, [ecx]
        push esi
        call dword ptr [edx+4]
    check_active:
        mov al, [esi+8]
        test al, al
        je observer_done
        mov ecx, [esi+1ADh]
        test ecx, ecx
        je observer_done
        mov eax, [ecx]
        call dword ptr [eax]
        push eax
        call route_view_value_0060e960
        add esp, 4
    observer_done:
        pop esi
        ret 4
    }
}
__declspec(naked) std::uint32_t __fastcall refresh_bitmap_observer_0061af30(void*, void*) {
    __asm { jmp apply_control_child_configuration_00609d40 }
}
__declspec(naked) std::uint32_t __fastcall activate_bitmap_observer_0061b0f0(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov al, [esi+8]
        test al, al
        jne activate_done
        mov byte ptr [esi+8], 1
        call current_view_value_0060e980
        mov [esi+1B5h], eax
        mov esi, [esi+1ADh]
        test esi, esi
        je activate_done
        mov eax, [esi]
        mov ecx, esi
        call dword ptr [eax]
        push eax
        call route_view_value_0060e960
        mov edx, [esi]
        add esp, 4
        mov ecx, esi
        call dword ptr [edx+24h]
        mov eax, [esi]
        mov ecx, esi
        pop esi
        jmp dword ptr [eax]
    activate_done:
        pop esi
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall deactivate_bitmap_observer_0061b140(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        cmp byte ptr [esi+8], 1
        jne deactivate_done
        mov ecx, [esi+1ADh]
        mov byte ptr [esi+8], 0
        test ecx, ecx
        je restore_value
        mov eax, [ecx]
        call dword ptr [eax+28h]
    restore_value:
        mov esi, [esi+1B5h]
        test esi, esi
        je deactivate_done
        push esi
        call route_view_value_0060e960
        add esp, 4
    deactivate_done:
        pop esi
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall bind_bitmap_observer_view_0061b1f0(void*, void*, std::uint32_t) {
    __asm {
        mov eax, [esp+4]
        push esi
        push eax
        mov esi, ecx
        call bind_layout_event_view_00609d10
        mov ecx, esi
        call register_layout_allocation_00609e60
        pop esi
        ret 4
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
