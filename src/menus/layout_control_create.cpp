#include "layout_controls.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00613BB0..00613C52.
__declspec(noinline) void* __fastcall initialize_layout_control_00613bb0(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; void* resource; void** output; const char* font; std::uint32_t text, mode, height, width, y, x; }; volatile Capture saved;
    saved.control = control;
    saved.cursor = cursor;
    initialize_layout_base_00609880(saved.control, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    __asm {
        lea eax, [ebp+8]
        mov saved.output, eax
    }
    field<std::uint8_t>(saved.control, 0x1AD) = 0;
    field<void*>(saved.control, 0x1AE) = static_cast<std::uint8_t*>(saved.control) + 0x12;
    field<void* const*>(saved.control, 0) = layout_text_control_table_006fa130;
    saved.resource = nullptr;
    if (mem_allocate_005cfce4(saved.output, 0x6B)) {
        __asm {
            mov eax, dword ptr [ebp+8]
            mov saved.resource, eax
        }
        if (saved.resource) {
            saved.font = static_cast<const char*>(saved.record) + 0x305;
            saved.text = field<std::uint32_t>(saved.record, 0x327);
            saved.mode = field<std::uint32_t>(saved.record, 0x431);
            saved.height = field<std::uint32_t>(saved.record, 0x110);
            saved.width = field<std::uint32_t>(saved.record, 0x10C);
            saved.y = field<std::uint32_t>(saved.record, 0x108);
            saved.x = field<std::uint32_t>(saved.record, 0x104);
            saved.resource = initialize_layout_text_sprite_00615260(saved.resource, nullptr, saved.x, saved.y, saved.width, saved.height, saved.mode, saved.text, saved.font);
        }
    }
    field<void*>(saved.control, 0x12) = saved.resource;
    if (saved.resource) {
        auto style = field<std::uint32_t>(saved.record, 0x43D);
        invoke<void>(saved.resource, 0x84, style);
    }
    apply_layout_text_color_00613d00(saved.control, nullptr);
    return saved.control;
}

// NR2003.exe 00613E10..00613E9E.
__declspec(noinline) void* __fastcall initialize_layout_control_00613e10(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; void* resource; void** output; }; volatile Capture saved;
    saved.control = control;
    saved.cursor = cursor;
    initialize_layout_base_00609880(saved.control, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    __asm {
        lea eax, [ebp+8]
        mov saved.output, eax
    }
    field<void* const*>(saved.control, 0) = layout_rectangle_control_table_006fa230;
    saved.resource = nullptr;
    if (mem_allocate_005cfce4(saved.output, 0x4B)) {
        __asm {
            mov eax, dword ptr [ebp+8]
            mov saved.resource, eax
        }
        if (saved.resource) {
            std::uint32_t color;
            auto low = field<std::uint8_t>(saved.record, 0x2F9);
            auto second = field<std::uint8_t>(saved.record, 0x2FA);
            auto third = field<std::uint8_t>(saved.record, 0x2FB);
            auto fourth = field<std::uint8_t>(saved.record, 0x2FC);
            color = low | (static_cast<std::uint32_t>(second) << 8) | (static_cast<std::uint32_t>(third) << 16) | (static_cast<std::uint32_t>(fourth) << 24);
            auto height = field<std::uint32_t>(saved.record, 0x110);
            auto width = field<std::uint32_t>(saved.record, 0x10C);
            auto y = field<std::uint32_t>(saved.record, 0x108);
            auto x = field<std::uint32_t>(saved.record, 0x104);
            saved.resource = initialize_layout_rectangle_sprite_00615640(saved.resource, nullptr, x, y, width, height, color);
        }
    }
    field<void*>(saved.control, 0x12) = saved.resource;
    return saved.control;
}

// NR2003.exe 006143C0..00614428.
__declspec(noinline) void* __fastcall initialize_layout_control_006143c0(void* control, void*, LayoutCursor* cursor) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; void* resource; void** output; }; volatile Capture saved;
    saved.control = control;
    saved.cursor = cursor;
    initialize_layout_base_00609880(saved.control, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    __asm {
        lea eax, [ebp+8]
        mov saved.output, eax
    }
    field<void* const*>(saved.control, 0) = layout_empty_control_table_006fa340;
    saved.resource = nullptr;
    if (mem_allocate_005cfce4(saved.output, 0x4F)) {
        __asm {
            mov eax, dword ptr [ebp+8]
            mov saved.resource, eax
        }
        if (saved.resource) {
            auto height = field<std::uint32_t>(saved.record, 0x110);
            auto width = field<std::uint32_t>(saved.record, 0x10C);
            auto y = field<std::uint32_t>(saved.record, 0x108);
            auto x = field<std::uint32_t>(saved.record, 0x104);
            saved.resource = initialize_layout_empty_sprite_00613980(saved.resource, nullptr, x, y, width, height);
        }
    }
    field<void*>(saved.control, 0x12) = saved.resource;
    return saved.control;
}

// NR2003.exe 00613F50..00614074.
__declspec(noinline) void* __fastcall initialize_layout_control_00613f50(void* control, void*, LayoutCursor* cursor, std::uint32_t) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; void* bitmap; void* resource; void** output; const char* name; }; volatile Capture saved;
    saved.control = control;
    saved.cursor = cursor;
    initialize_layout_base_00609880(saved.control, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.control, 0) = layout_bitmap_control_table_006fa2b0;
    field<std::uint32_t>(saved.control, 0x1B5) = 0;
    auto present = field<std::uint8_t>(saved.record, 0x32F);
    saved.name = static_cast<const char*>(saved.record) + 0x32F;
    field<void*>(saved.control, 0x1B1) = nullptr;
    field<void*>(saved.control, 0x1AD) = nullptr;
    if (!present) return saved.control;
    __asm {
        mov eax, saved.name
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        mov saved.bitmap, eax
    }
    field<void*>(saved.control, 0x1B1) = saved.bitmap;
    if (!saved.bitmap) return saved.control;
    auto scaled = field<std::uint8_t>(saved.record, 0x181);
    __asm {
        lea eax, [ebp+8]
        mov saved.output, eax
    }
    saved.resource = nullptr;
    if (scaled) {
        if (mem_allocate_005cfce4(saved.output, 0xF0)) {
            __asm {
                mov eax, dword ptr [ebp+8]
                mov saved.resource, eax
            }
            if (saved.resource) {
                auto height = field<std::uint32_t>(saved.record, 0x110);
                auto* pixels = field<void*>(saved.bitmap, 0xC);
                auto width = field<std::uint32_t>(saved.record, 0x10C);
                auto x = field<std::uint32_t>(saved.record, 0x104);
                auto y = field<std::uint32_t>(saved.record, 0x108);
                saved.resource = initialize_layout_scaled_bitmap_sprite_00615940(saved.resource, nullptr, x, y, 0, 0, pixels, width, height);
            }
        }
    } else {
        if (mem_allocate_005cfce4(saved.output, 0xF0)) {
            __asm {
                mov eax, dword ptr [ebp+8]
                mov saved.resource, eax
            }
            if (saved.resource) {
                auto* pixels = field<void*>(saved.bitmap, 0xC);
                auto y = field<std::uint32_t>(saved.record, 0x108);
                auto x = field<std::uint32_t>(saved.record, 0x104);
                saved.resource = initialize_layout_bitmap_sprite_00615880(saved.resource, nullptr, x, y, 0, 0, pixels);
            }
        }
    }
    field<void*>(saved.control, 0x12) = saved.resource;
    if (saved.resource) {
        auto enabled = field<std::uint8_t>(saved.record, 0x180);
        field<void*>(saved.control, 0x1AD) = saved.bitmap;
        if (enabled) enable_layout_identity_00609c90(saved.control, nullptr, 1);
    } else {
        __asm {
            mov eax, saved.bitmap
            push eax
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::release_00612950
        }
        field<void*>(saved.control, 0x1B1) = nullptr;
    }
    return saved.control;
}

// NR2003.exe 00609C90..00609CA6. Keep the real incoming word for the virtual tail.
__declspec(naked) void __fastcall enable_layout_identity_00609c90(void*, void*, std::uint32_t) {
    __asm {
        mov ecx, dword ptr [ecx+12h]
        test ecx, ecx
        jz no_identity
        mov edx, dword ptr [esp+4]
        mov eax, dword ptr [ecx]
        mov dword ptr [esp+4], edx
        jmp dword ptr [eax+50h]
    no_identity:
        ret 4
    }
}

// NR2003.exe 00613D00..00613D31.
__declspec(noinline) void __fastcall apply_layout_text_color_00613d00(void* control, void*) {
    struct Capture { const char* color; void* slot; void* resource; const volatile std::uintptr_t* table; }; volatile Capture saved;
    auto* record = field<void*>(control, 0xE);
    saved.color = reinterpret_cast<const char*>(reinterpret_cast<std::uint32_t>(record) + 0x1CCu);
    if (!*reinterpret_cast<const volatile char*>(saved.color)) return;
    saved.slot = field<void*>(control, 0x1AE);
    saved.resource = field<void*>(saved.slot, 0);
    if (!saved.resource) return;
    saved.table = field<const volatile std::uintptr_t*>(saved.resource, 0);
    __asm {
        mov ecx, saved.slot
        push ecx
        mov edx, esp
        mov eax, saved.color
        push eax
        push edx
        call parse_layout_color_005fa970
        add esp, 8
        mov ecx, saved.resource
        mov edi, saved.table
        call dword ptr [edi+78h]
    }
}
}
