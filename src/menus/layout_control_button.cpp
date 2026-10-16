#include "layout_controls.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 0060B460..0060B634.
__declspec(noinline) void* __fastcall initialize_layout_control_0060b460(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; void* first; void* second; void* fourth; void* resource; const char* name; void** output; }; volatile Capture saved;
    saved.cursor = cursor;
    saved.control = control;
    initialize_layout_button_list_0060ac10(saved.control, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void*>(saved.control, 0x1DA) = nullptr;
    field<void*>(saved.control, 0x1DE) = nullptr;
    field<void*>(saved.control, 0x1E2) = nullptr;
    field<void*>(saved.control, 0x1E6) = nullptr;
    field<void*>(saved.control, 0x1EA) = nullptr;
    saved.name = static_cast<const char*>(saved.record) + 0x1CC;
    field<void* const*>(saved.control, 0) = layout_button_table_006f9d80;
    for (std::uint32_t i = 0; i < 5; ++i) field<std::uint32_t>(saved.control, 0x1EE + i * 4u) = field<std::uint32_t>(saved.control, 0x1DA + i * 4u);
    field<std::uint8_t>(saved.control, 0x16) = 0;
    __asm {
        mov eax, saved.name
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        mov saved.first, eax
    }
    saved.name = static_cast<const char*>(saved.record) + 0x1ED;
    field<void*>(saved.control, 0x1DA) = saved.first;
    __asm {
        mov eax, saved.name
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        mov saved.second, eax
    }
    saved.name = static_cast<const char*>(saved.record) + 0x20E;
    field<void*>(saved.control, 0x1DE) = saved.second;
    __asm {
        mov eax, saved.name
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        mov dword ptr [ebp+8], eax
        mov saved.resource, eax
    }
    saved.name = static_cast<const char*>(saved.record) + 0x22F;
    field<void*>(saved.control, 0x1E2) = saved.resource;
    __asm {
        mov eax, saved.name
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        mov saved.fourth, eax
    }
    field<void*>(saved.control, 0x1E6) = saved.fourth;
    if (!saved.first) {
        if (saved.second) {
            __asm {
                mov eax, saved.second
                push eax
                call resource_manager_00611db0
                mov ecx, eax
                call ResourceManager::release_00612950
            }
        }
        __asm {
            mov eax, dword ptr [ebp+8]
            mov saved.resource, eax
        }
        if (saved.resource) {
            __asm {
                mov eax, saved.resource
                push eax
                call resource_manager_00611db0
                mov ecx, eax
                call ResourceManager::release_00612950
            }
        }
        if (saved.fourth) {
            __asm {
                mov eax, saved.fourth
                push eax
                call resource_manager_00611db0
                mov ecx, eax
                call ResourceManager::release_00612950
            }
        }
        return saved.control;
    }
    if (!saved.second) {
        saved.name = static_cast<const char*>(saved.record) + 0x1CC;
        __asm {
            mov eax, saved.name
            push eax
            call resource_manager_00611db0
            mov ecx, eax
            call load_bitmap_name_00611f50
            mov saved.resource, eax
        }
        field<void*>(saved.control, 0x1DE) = saved.resource;
    }
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.resource, eax
    }
    if (!saved.resource) {
        saved.name = static_cast<const char*>(saved.record) + 0x1CC;
        __asm {
            mov eax, saved.name
            push eax
            call resource_manager_00611db0
            mov ecx, eax
            call load_bitmap_name_00611f50
            mov saved.resource, eax
        }
        field<void*>(saved.control, 0x1E2) = saved.resource;
    }
    if (!saved.fourth) {
        saved.name = static_cast<const char*>(saved.record) + 0x1CC;
        __asm {
            mov eax, saved.name
            push eax
            call resource_manager_00611db0
            mov ecx, eax
            call load_bitmap_name_00611f50
            mov saved.resource, eax
        }
        field<void*>(saved.control, 0x1E6) = saved.resource;
    }
    __asm {
        lea eax, [ebp+8]
        mov saved.output, eax
    }
    saved.resource = nullptr;
    if (mem_allocate_005cfce4(saved.output, 0xF0)) {
        __asm {
            mov eax, dword ptr [ebp+8]
            mov saved.resource, eax
        }
        if (saved.resource) {
            auto* bitmap = field<void*>(saved.first, 0xC);
            auto y = field<std::uint32_t>(saved.record, 0x108);
            auto x = field<std::uint32_t>(saved.record, 0x104);
            saved.resource = initialize_layout_bitmap_sprite_00615880(saved.resource, nullptr, x, y, 0, 0, bitmap);
        }
    }
    field<void*>(saved.control, 0x12) = saved.resource;
    if (saved.resource) {
        field<void*>(saved.control, 0x202) = saved.resource;
        field<std::uint8_t>(saved.control, 0x16) = 1;
        for (std::uint32_t i = 0; i < 5; ++i) field<std::uint32_t>(saved.control, 0x1EE + i * 4u) = field<std::uint32_t>(saved.control, 0x1DA + i * 4u);
    }
    return saved.control;
}
}
