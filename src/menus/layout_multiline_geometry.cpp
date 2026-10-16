#include "layout_multiline_interaction.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD600..005FD67C.
__declspec(noinline) std::uint32_t* __fastcall multiline_content_rectangle_005fd600(void* control, void*, std::uint32_t*) {
    struct Capture { void* control; void* child; void* returned; std::uint32_t left, top, right, bottom; std::uint32_t* output; }; volatile Capture saved;
    std::uint32_t scratch[8];
    saved.control = control;
    field<std::uint32_t>(scratch, 12) = 0;
    field<std::uint32_t>(scratch, 8) = 0;
    field<std::uint32_t>(scratch, 0) = 0;
    field<std::uint32_t>(scratch, 4) = 0;
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        lea edx, scratch
        push edx
        call dword ptr [eax+64h]
    }
    saved.child = field<void*>(field<void*>(saved.control, 0x1B2), 0);
    if (saved.child) {
        saved.returned = measure_multiline_text_005fd6c0(saved.child, nullptr, scratch + 4);
        saved.left = field<std::uint32_t>(saved.returned, 0);
        saved.top = field<std::uint32_t>(saved.returned, 4);
        saved.right = field<std::uint32_t>(saved.returned, 8);
        saved.bottom = field<std::uint32_t>(saved.returned, 12);
    } else {
        saved.right = field<std::uint32_t>(scratch, 8);
        saved.top = field<std::uint32_t>(scratch, 4);
        saved.bottom = field<std::uint32_t>(scratch, 12);
        saved.left = field<std::uint32_t>(scratch, 0);
    }
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.output, eax
    }
    field<std::uint32_t>(saved.output, 0) = saved.left;
    field<std::uint32_t>(saved.output, 4) = saved.top;
    field<std::uint32_t>(saved.output, 8) = saved.right;
    field<std::uint32_t>(saved.output, 12) = saved.bottom;
    return saved.output;
}

// NR2003.exe 005FD6A0..005FD6BD. Established draw callers ignore residual EAX.
__declspec(noinline) void __fastcall draw_multiline_child_005fd6a0(void* control, void*, std::uint32_t, std::uint32_t) {
    void* child = field<void*>(field<void*>(control, 0x1B2), 0);
    if (child) {
        __asm {
            mov ecx, child
            mov edx, dword ptr [ecx]
            push dword ptr [ebp+0Ch]
            push dword ptr [ebp+8]
            call dword ptr [edx+54h]
        }
    }
}

// NR2003.exe 005FD6C0..005FD80D.
__declspec(noinline) std::uint32_t* __fastcall measure_multiline_text_005fd6c0(void* sprite, void*, std::uint32_t*) {
    struct Capture { void* sprite; BffResource* font; std::uint32_t left, top, right, bottom, pitch, cursor, remaining, first, maximum, width, mode, half; const std::uint16_t* text; std::uint32_t* output; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.font = field<BffResource*>(saved.sprite, 0x6F);
    saved.left = field<std::uint32_t>(saved.sprite, 8);
    saved.top = field<std::uint32_t>(saved.sprite, 12);
    saved.right = field<std::uint32_t>(saved.sprite, 16);
    saved.bottom = field<std::uint32_t>(saved.sprite, 20);
    if (saved.font) {
        saved.bottom = field<std::uint32_t>(saved.font, 12);
        saved.pitch = field<std::uint32_t>(saved.font, 16) + saved.bottom;
        saved.pitch += field<std::uint32_t>(saved.sprite, 0x7B) + 1u;
        saved.cursor = field<std::uint32_t>(saved.sprite, 0x53);
        saved.first = field<std::uint32_t>(saved.sprite, 0x5F);
        if (static_cast<std::int32_t>(saved.first) > 0) saved.cursor += saved.first * 4u;
        saved.remaining = field<std::uint32_t>(saved.sprite, 0x63);
        saved.maximum = 0;
        if (saved.first != saved.remaining) {
            saved.remaining -= saved.first;
            saved.bottom += saved.remaining * saved.pitch;
            do {
                auto node = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
                saved.text = field<const std::uint16_t*>(node, 0);
                saved.width = static_cast<std::uint32_t>(text_width_005fa4d0(saved.font, nullptr, saved.text, 0, 0));
                if (static_cast<std::int32_t>(saved.width) > static_cast<std::int32_t>(saved.maximum)) saved.maximum = saved.width;
                saved.cursor += 4u;
                saved.remaining -= 1u;
            } while (saved.remaining);
        }
        if (static_cast<std::int32_t>(saved.bottom) > static_cast<std::int32_t>(saved.pitch)) saved.bottom -= saved.pitch;
        else saved.bottom = 0;
        saved.mode = field<std::uint32_t>(saved.sprite, 0x77);
        if (saved.mode == 0) {
            saved.left = field<std::uint32_t>(saved.sprite, 8);
            saved.right = saved.left + saved.maximum;
        } else if (saved.mode == 1) {
            saved.left = field<std::uint32_t>(saved.sprite, 8);
            saved.width = field<std::uint32_t>(saved.sprite, 16) - saved.left - saved.maximum;
            saved.right = field<std::uint32_t>(saved.sprite, 16) - saved.left + saved.left + 1u;
            saved.left = saved.width + saved.left + 1u;
        } else if (saved.mode == 2) {
            saved.left = field<std::uint32_t>(saved.sprite, 8);
            saved.half = static_cast<std::uint32_t>(static_cast<std::int32_t>(saved.maximum) / 2);
            saved.first = field<std::uint32_t>(saved.sprite, 8);
            saved.width = field<std::uint32_t>(saved.sprite, 16) - saved.left + 1u;
            saved.left = static_cast<std::uint32_t>(static_cast<std::int32_t>(saved.width) / 2) - saved.half + saved.first;
            saved.width = field<std::uint32_t>(saved.sprite, 16) - saved.first + 1u;
            saved.right = static_cast<std::uint32_t>(static_cast<std::int32_t>(saved.width) / 2) + saved.half + saved.first;
        } else {
            saved.left = field<std::uint32_t>(saved.sprite, 8);
            saved.top = field<std::uint32_t>(saved.sprite, 12);
            saved.right = field<std::uint32_t>(saved.sprite, 16);
            saved.bottom = field<std::uint32_t>(saved.sprite, 20);
        }
        if (saved.mode <= 2u) {
            saved.top = field<std::uint32_t>(saved.sprite, 12);
            saved.bottom += saved.top;
        }
    }
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.output, eax
    }
    field<std::uint32_t>(saved.output, 0) = saved.left;
    field<std::uint32_t>(saved.output, 4) = saved.top;
    field<std::uint32_t>(saved.output, 8) = saved.right;
    field<std::uint32_t>(saved.output, 12) = saved.bottom;
    return saved.output;
}

// NR2003.exe 005FDA40..005FDAA2.
__declspec(noinline) std::uint32_t __fastcall offset_multiline_control_005fda40(void* control, void*, std::uint32_t, std::uint32_t) {
    struct Capture { void* control; std::uint32_t x, y; }; volatile Capture saved;
    std::uint32_t scratch[6];
    saved.control = control;
    field<std::uint32_t>(scratch, 20) = 0;
    field<std::uint32_t>(scratch, 0) = 0;
    field<std::uint32_t>(scratch, 4) = 0;
    field<std::uint32_t>(scratch, 16) = 0;
    field<std::uint32_t>(scratch, 8) = 0;
    field<std::uint32_t>(scratch, 12) = 0;
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        lea edx, scratch
        add edx, 8
        push edx
        call dword ptr [eax+64h]
        mov edx, dword ptr [ebp+8]
        mov saved.x, edx
    }
    saved.x += field<std::uint32_t>(scratch, 8);
    __asm {
        mov ecx, dword ptr [ebp+0Ch]
        mov saved.y, ecx
    }
    saved.y += field<std::uint32_t>(scratch, 12);
    field<std::uint32_t>(scratch, 0) = saved.x;
    field<std::uint32_t>(scratch, 4) = saved.y;
    return move_layout_resource_00609fb0(saved.control, nullptr, scratch);
}

// NR2003.exe 00609EB0..00609F26.
__declspec(noinline) std::uint32_t* __fastcall layout_control_rectangle_00609eb0(void* control, void*, std::uint32_t* output) {
    struct Capture { void* control; void* identity; std::uint32_t* output; std::uint32_t left, top, right, bottom, width, height; }; volatile Capture saved;
    saved.control = control;
    saved.identity = field<void*>(saved.control, 0x12);
    if (saved.identity) {
        saved.left = field<std::uint32_t>(saved.identity, 8);
        saved.top = field<std::uint32_t>(saved.identity, 12);
        saved.right = field<std::uint32_t>(saved.identity, 16);
        saved.bottom = field<std::uint32_t>(saved.identity, 20);
        saved.output = output;
        field<std::uint32_t>(saved.output, 8) = saved.right;
        field<std::uint32_t>(saved.output, 12) = saved.bottom;
        field<std::uint32_t>(saved.output, 0) = saved.left;
        field<std::uint32_t>(saved.output, 4) = saved.top;
    } else {
        saved.output = output;
        field<std::uint32_t>(saved.output, 8) = field<std::uint32_t>(saved.control, 0x1A1);
        field<std::uint32_t>(saved.output, 12) = field<std::uint32_t>(saved.control, 0x1A5);
        saved.left = field<std::uint32_t>(saved.control, 0x1A1);
        saved.right = field<std::uint32_t>(saved.output, 8);
        field<std::uint32_t>(saved.output, 0) = saved.left;
        saved.top = field<std::uint32_t>(saved.control, 0x1A5);
        saved.identity = field<void*>(saved.control, 0xE);
        field<std::uint32_t>(saved.output, 4) = saved.top;
        saved.width = field<std::uint32_t>(saved.identity, 0x10C);
        saved.height = field<std::uint32_t>(saved.identity, 0x110);
        saved.right += saved.width - 1u;
        saved.bottom = field<std::uint32_t>(saved.output, 12);
        field<std::uint32_t>(saved.output, 8) = saved.right;
        field<std::uint32_t>(saved.output, 12) = saved.bottom + saved.height - 1u;
    }
    return saved.output;
}
}
