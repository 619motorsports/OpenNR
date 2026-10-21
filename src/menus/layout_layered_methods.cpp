#include "layout_layered_methods.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616DD0..00616E96 allocates through the original public text word.
__declspec(noinline) std::uint32_t __fastcall replace_layered_text_00616dd0(void* sprite, void*, const std::uint16_t*) {
    struct Capture { void* sprite; const std::uint16_t* text; void* old; std::uint32_t result; }; volatile Capture saved;
    saved.sprite = sprite;
    __asm {
        mov eax, [ebp+8]
        mov saved.text, eax
    }
    saved.old = field<void*>(saved.sprite, 0x7B);
    __asm {
        mov eax, saved.old
        push eax
        push saved.text
        call equal_layout_text_005faa90
        add esp, 8
        mov saved.result, eax
    }
    if (static_cast<std::uint8_t>(saved.result)) return saved.result;
    auto* table = field<const volatile std::uintptr_t*>(saved.sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(saved.sprite);
    auto* old = field<void*>(saved.sprite, 0x7B);
    if (old) {
        mem_free_005cfccc(old);
        field<void*>(saved.sprite, 0x7B) = nullptr;
    }
    if (saved.text) {
        __asm {
            push saved.text
            call layout_text_length_005fa9d0
            lea eax, [eax+eax+2]
            push eax
            lea eax, [ebp+8]
            push eax
            call mem_allocate_005cfce4
            mov edx, [ebp+8]
            add esp, 0Ch
            neg eax
            sbb eax, eax
            and eax, edx
            mov saved.result, eax
        }
        field<std::uint32_t>(saved.sprite, 0x7B) = saved.result;
        if (saved.result) copy_layout_text_005fa9f0(reinterpret_cast<std::uint16_t*>(saved.result), saved.text);
    }
    const auto count = field<std::int32_t>(saved.sprite, 0x47);
    if (count > 0) {
        const auto fonts = field<std::uintptr_t>(saved.sprite, 0x5F);
        for (std::uint32_t index = 0; index < static_cast<std::uint32_t>(count); ++index) {
            auto* font = field<BffResource*>(reinterpret_cast<void*>(fonts), index * 4u);
            if (!font) continue;
            const auto text = field<const std::uint16_t*>(saved.sprite, 0x7B);
            const auto width = text_width_005fa4d0(font, nullptr, text, 0, 0);
            const auto widths = field<std::uintptr_t>(saved.sprite, 0x57);
            field<std::uint32_t>(reinterpret_cast<void*>(widths), index * 4u) = width;
            font = field<BffResource*>(reinterpret_cast<void*>(fonts), index * 4u);
            const auto descent = field<std::uint32_t>(font, 0x10);
            const auto ascent = field<std::uint32_t>(font, 0xC);
            const auto heights = field<std::uintptr_t>(saved.sprite, 0x5B);
            field<std::uint32_t>(reinterpret_cast<void*>(heights), index * 4u) = descent + ascent + 1u;
        }
    }
    __asm {
        mov ecx, saved.sprite
        mov eax, [ecx]
        call dword ptr [eax+68h]
        mov ecx, saved.sprite
        mov edx, [ecx]
        call dword ptr [edx+8]
        mov saved.result, eax
    }
    return saved.result;
}

// Main 00616EA0..00616EE3 dispatches only catalog result one.
__declspec(noinline) std::uint32_t __fastcall set_layered_catalog_text_00616ea0(void* sprite, void*, std::uint32_t identifier) {
    std::uint16_t text[4096];
    auto result = translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr,
        static_cast<volatile std::uint32_t&>(identifier), text, 4095);
    if (result == 1) {
        __asm {
            mov ecx, sprite
            mov edx, [ecx]
            lea eax, text
            push eax
            call dword ptr [edx+70h]
            mov result, eax
        }
    }
    return result;
}

// Main 00616EF0..00616F27 always dispatches the widened temporary.
__declspec(noinline) std::uint32_t __fastcall set_layered_byte_text_00616ef0(void* sprite, void*, const std::uint8_t* input) {
    std::uint16_t text[4096];
    widen_font_bytes_005faa60(text, static_cast<const std::uint8_t* volatile&>(input));
    std::uint32_t result;
    __asm {
        mov ecx, sprite
        mov edx, [ecx]
        lea eax, text
        push eax
        call dword ptr [edx+70h]
        mov result, eax
    }
    return result;
}

// Main 006170D0..006170E5 captures the table between the two stores.
__declspec(noinline) std::uint32_t __fastcall move_layered_anchor_006170d0(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    const auto first = static_cast<volatile std::uint32_t&>(x);
    const auto second = static_cast<volatile std::uint32_t&>(y);
    field<std::uint32_t>(sprite, 0x6F) = first;
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    field<std::uint32_t>(sprite, 0x73) = second;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x68 / 4])(sprite);
}
}
