#include "layout_composite_sprite_methods.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

void __fastcall dispose_bitmap_text_sprite_0060a7e0(void* sprite, void*) {
    void* const volatile original = sprite;
    field<void* const*>(original, 0) = layout_bitmap_text_sprite_table_006f9c28;
    dispose_layered_text_00616a60(static_cast<char*>(original) + 0x137, nullptr);
    dispose_view_resource_base_00615080(static_cast<char*>(original) + 0x47, nullptr);
    dispose_view_resource_base_00615080(original, nullptr);
}

// Main 0060A810, 47 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall draw_bitmap_text_sprite_0060a810(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0x8]
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esp + 0x14]
        mov eax, dword ptr [esi + 0x47]
        lea ecx, [esi + 0x47]
        push edi
        push ebx
        call dword ptr [eax + 0x54]
        mov edx, dword ptr [esi + 0x137]
        lea ecx, [esi + 0x137]
        push edi
        push ebx
        call dword ptr [edx + 0x54]
        pop edi
        pop esi
        pop ebx
        ret 0x8
    }
}

// Main 0060CF80, 33 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall invalidate_bitmap_text_sprite_0060cf80(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call invalidate_view_resource_006150b0
        mov eax, dword ptr [esi + 0x47]
        lea ecx, [esi + 0x47]
        call dword ptr [eax + 0x8]
        mov edx, dword ptr [esi + 0x137]
        lea ecx, [esi + 0x137]
        pop esi
        jmp dword ptr [edx + 0x8]
    }
}

// Main 0060CFB0, 45 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall set_bitmap_text_sprite_order_0060cfb0(void*, void*, std::uint32_t) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0xc]
        mov esi, ecx
        push edi
        call set_view_resource_order_006151b0
        mov eax, dword ptr [esi + 0x47]
        lea ecx, [esi + 0x47]
        push edi
        call dword ptr [eax + 0xc]
        mov edx, dword ptr [esi + 0x137]
        lea ecx, [esi + 0x137]
        push edi
        call dword ptr [edx + 0xc]
        pop edi
        pop esi
        ret 0x4
    }
}

// Main 0060CFE0, 9 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall bitmap_text_sprite_order_0060cfe0(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 0x47]
        add ecx, 0x47
        jmp dword ptr [eax + 0x10]
    }
}

// Main 0060CFF0, 33 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall hide_bitmap_text_sprite_0060cff0(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call hide_view_resource_006151e0
        mov eax, dword ptr [esi + 0x47]
        lea ecx, [esi + 0x47]
        call dword ptr [eax + 0x14]
        mov edx, dword ptr [esi + 0x137]
        lea ecx, [esi + 0x137]
        pop esi
        jmp dword ptr [edx + 0x14]
    }
}

// Main 0060D020, 33 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall show_bitmap_text_sprite_0060d020(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call show_view_resource_00615200
        mov eax, dword ptr [esi + 0x47]
        lea ecx, [esi + 0x47]
        call dword ptr [eax + 0x18]
        mov edx, dword ptr [esi + 0x137]
        lea ecx, [esi + 0x137]
        pop esi
        jmp dword ptr [edx + 0x18]
    }
}

// Main 0060D050, 70 bytes. Keep the native tail, captures, and pending words.
__declspec(naked) std::uint32_t __fastcall move_bitmap_text_sprite_0060d050(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0x8]
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esp + 0x14]
        mov eax, dword ptr [esi + 0x47]
        lea ecx, [esi + 0x47]
        push edi
        push ebx
        call dword ptr [eax + 0x20]
        mov eax, dword ptr [esi + 0x1be]
        mov edx, dword ptr [esi + 0x137]
        add eax, edi
        lea ecx, [esi + 0x137]
        push eax
        mov eax, dword ptr [esi + 0x1ba]
        add eax, ebx
        push eax
        call dword ptr [edx + 0x20]
        mov ecx, esi
        call merge_composite_bounds_0060a920
        pop edi
        pop esi
        pop ebx
        ret 0x8
    }
}

namespace {
std::uint32_t ready(void* sprite, std::uint32_t slot) {
    void* const volatile original = sprite;
    auto* bitmap = static_cast<char*>(original) + 0x47;
    auto* table = field<void**>(bitmap, 0);
    using Test = std::uint8_t (__thiscall*)(void*);
    if (!reinterpret_cast<Test>(table[slot / 4])(bitmap)) return 0;
    auto* text = static_cast<char*>(original) + 0x137;
    table = field<void**>(text, 0);
    return reinterpret_cast<Test>(table[slot / 4])(text) ? 1u : 0u;
}
}
std::uint32_t __fastcall bitmap_text_sprite_ready_0060d0a0(void* sprite, void*) {
    return ready(sprite, 0);
}
std::uint32_t __fastcall bitmap_text_sprite_live_0060d0d0(void* sprite, void*) {
    return ready(sprite, 0x28);
}
__declspec(noinline) void* __fastcall destroy_bitmap_text_sprite_0060d100(void* sprite, void*, std::uint32_t) {
    void* const volatile original = sprite;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_bitmap_text_sprite_0060a7e0(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) mem_free_005cfccc(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
