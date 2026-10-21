#include "layout_radio_group.h"
#include "../core/crt_startup.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
// Main 0060A200..0060A33F captures the child count and refreshes each table after callbacks.
void* __fastcall layout_group_bounds_0060a200(void* group, void*) {
    struct Capture { void* group; std::uint32_t count, cursor; void* child; }; volatile Capture saved;
    saved.group = group;
    auto& initialized = static_cast<volatile std::uint8_t&>(layout_group_bounds_initialized_00f7280c);
    const auto previous = initialized;
    if (!(previous & 1u)) {
        initialized = previous | 1u;
        for (std::uint32_t i = 0; i != 4; ++i) field<std::uint32_t>(layout_group_bounds_00f727fc, i * 4u) = 0;
        core::register_exit_006c4f40(finalize_layout_group_bounds_0060a340);
    }
    saved.count = field<std::uint32_t>(saved.group, 0x5AD);
    bool found = false;
    if (static_cast<std::int32_t>(saved.count) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.group) + 0x1ADu;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            auto* table = field<const volatile std::uintptr_t*>(saved.child, 0);
            if (static_cast<std::uint8_t>(reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x58 / 4])(saved.child))) {
                table = field<const volatile std::uintptr_t*>(saved.child, 0);
                auto* rectangle = reinterpret_cast<void*(__thiscall*)(void*)>(table[0x68 / 4])(saved.child);
                if (!found) {
                    const auto x1 = field<std::uint32_t>(rectangle, 0);
                    const auto y1 = field<std::uint32_t>(rectangle, 4);
                    const auto x2 = field<std::uint32_t>(rectangle, 8);
                    const auto y2 = field<std::uint32_t>(rectangle, 12);
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 0) = x1;
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 4) = y1;
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 8) = x2;
                    found = true;
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 12) = y2;
                } else {
                    for (std::uint32_t offset = 0; offset != 16; offset += 4) {
                        const auto value = field<std::int32_t>(rectangle, offset);
                        const auto current = field<std::int32_t>(layout_group_bounds_00f727fc, offset);
                        if (offset < 8 ? value < current : value > current) field<std::int32_t>(layout_group_bounds_00f727fc, offset) = value;
                    }
                }
            }
            saved.cursor += 4u;
            saved.count -= 1u;
        } while (saved.count);
    }
    if (!found) {
        auto* table = field<const volatile std::uintptr_t*>(saved.group, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*)>(table[0x64 / 4])(saved.group, layout_group_bounds_00f727fc);
    }
    return layout_group_bounds_00f727fc;
}
__declspec(naked) void __cdecl finalize_layout_group_bounds_0060a340() {
    __asm { _emit 0xC3 }
}
// Main 0060A350..0060A381 preserves incoming EAX on an empty group.
__declspec(naked) std::uint32_t __fastcall offset_layout_group_0060a350(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push edi
        mov edi, [ecx+5ADh]
        test edi, edi
        jle offset_done
        push ebx
        mov ebx, [esp+10h]
        push ebp
        mov ebp, [esp+10h]
        push esi
        lea esi, [ecx+1ADh]
    offset_next:
        mov ecx, [esi]
        push ebx
        push ebp
        mov eax, [ecx]
        call dword ptr [eax+6Ch]
        add esi, 4
        dec edi
        jne offset_next
        pop esi
        pop ebp
        pop ebx
    offset_done:
        pop edi
        ret 8
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
