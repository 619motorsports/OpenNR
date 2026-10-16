#include "layout_controls.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 006153B0..006153F3.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_id_006153b0(void* sprite, void*, std::uint32_t identifier) {
    struct Capture { void* sprite; std::uint32_t result; }; volatile Capture saved;
    std::uint16_t text[4096];
    saved.sprite = sprite;
    saved.result = translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, identifier, text, 0xFFF);
    if (saved.result == 1) {
        // The callback receives the text pointer in EAX and supplies the raw return word.
        __asm {
            lea eax, text
            push eax
            mov ecx, saved.sprite
            mov edx, dword ptr [ecx]
            call dword ptr [edx+68h]
            mov saved.result, eax
        }
    }
    return saved.result;
}

// Readable body for 00615520. The entry shell retains the actual incoming EAX packet bits.
__declspec(noinline) static std::uint32_t __cdecl auto_size_layout_text_body(void* sprite, std::uint32_t incoming_eax) {
    struct Capture { void* sprite; BffResource* font; std::int32_t width, half; std::uint32_t raw, mode, x, y, result; const std::uint16_t* text; const volatile std::uintptr_t* table; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.raw = incoming_eax;
    saved.font = field<BffResource*>(saved.sprite, 0x4F);
    if (!saved.font) return saved.raw;
    saved.width = field<std::int32_t>(saved.sprite, 0x67);
    bool measure = !saved.width;
    if (!measure && field<std::uint32_t>(saved.sprite, 0x5F) == 2) {
        saved.raw = field<std::uint32_t>(saved.sprite, 0x47);
        measure = saved.raw != 0;
    }
    if (measure) {
        saved.mode = field<std::uint32_t>(saved.sprite, 0x5F);
        saved.text = field<const std::uint16_t*>(saved.sprite, 0x47);
        __asm {
            mov eax, saved.raw
            cmp saved.mode, 0
            setz al
            push eax
            push 0
            mov ecx, saved.text
            push ecx
            mov ecx, saved.font
            call text_width_005fa4d0
            mov saved.width, eax
        }
    }
    auto bottom = field<std::uint32_t>(saved.font, 0x10);
    auto top = field<std::uint32_t>(saved.font, 0xC);
    auto height = field<std::int32_t>(saved.sprite, 0x63);
    auto required = static_cast<std::int32_t>(bottom + top + 1u);
    if (required > height) field<std::int32_t>(saved.sprite, 0x63) = required;
    saved.result = field<std::uint32_t>(saved.sprite, 0x63);
    saved.table = field<const volatile std::uintptr_t*>(saved.sprite, 0);
    __asm {
        mov eax, saved.result
        mov edx, saved.table
        push eax
        push saved.width
        mov ecx, saved.sprite
        call dword ptr [edx+24h]
    }
    auto mode = field<std::uint32_t>(saved.sprite, 0x5F);
    if (mode == 0) {
        saved.y = field<std::uint32_t>(saved.sprite, 0x5B);
        saved.x = field<std::uint32_t>(saved.sprite, 0x57);
        saved.table = field<const volatile std::uintptr_t*>(saved.sprite, 0);
        __asm {
            mov eax, saved.table
            push saved.y
            mov ecx, saved.sprite
            push saved.x
            call dword ptr [eax+1Ch]
            mov saved.result, eax
        }
    } else if (mode == 1) {
        saved.x = field<std::uint32_t>(saved.sprite, 0x57);
        saved.y = field<std::uint32_t>(saved.sprite, 0x5B);
        saved.table = field<const volatile std::uintptr_t*>(saved.sprite, 0);
        saved.x = saved.x - static_cast<std::uint32_t>(saved.width) + 1u;
        __asm {
            mov eax, saved.table
            push saved.y
            mov ecx, saved.sprite
            push saved.x
            call dword ptr [eax+1Ch]
            mov saved.result, eax
        }
    } else if (mode == 2) {
        saved.y = field<std::uint32_t>(saved.sprite, 0x5B);
        saved.table = field<const volatile std::uintptr_t*>(saved.sprite, 0);
        __asm {
            mov eax, saved.width
            cdq
            sub eax, edx
            sar eax, 1
            mov saved.half, eax
        }
        saved.x = field<std::uint32_t>(saved.sprite, 0x57) - static_cast<std::uint32_t>(saved.half);
        __asm {
            mov eax, saved.half
            mov edi, saved.table
            push saved.y
            mov edx, saved.x
            mov ecx, saved.sprite
            push edx
            call dword ptr [edi+1Ch]
            mov saved.result, eax
        }
    } else return mode - 2u;
    return saved.result;
}

// NR2003.exe 00615520..006155CE.
__declspec(naked) std::uint32_t __fastcall auto_size_layout_text_00615520(void*, void*) {
    __asm {
        push eax
        push ecx
        call auto_size_layout_text_body
        add esp, 8
        ret
    }
}
}
