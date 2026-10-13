#include "bff_vertical.h"

#include <cstring>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) std::int32_t __fastcall text_metric_0c_005fa810(BffResource*, void*, const std::uint16_t*) {
    __asm {
        mov eax, [esp + 4]
        sub esp, 01ch
        test eax, eax
        push ebx
        mov ebx, ecx
        jz metric_default
        cmp word ptr [eax], 0
        jz metric_default
        push esi
        mov esi, eax
        mov ax, [eax]
        push edi
        test ax, ax
        mov edi, 0ffff8000h
        jz metric_finish
    metric_next:
        push eax
        lea eax, [esp + 010h]
        push eax
        mov ecx, ebx
        call copy_bff_glyph_005fa1a0
        mov eax, [esp + 018h]
        cmp ax, di
        jle metric_keep
        mov edi, eax
    metric_keep:
        mov ax, [esi + 2]
        add esi, 2
        test ax, ax
        jnz metric_next
    metric_finish:
        movsx eax, di
        pop edi
        pop esi
        pop ebx
        add esp, 01ch
        ret 4
    metric_default:
        mov eax, [ebx + 0ch]
        pop ebx
        add esp, 01ch
        ret 4
    }
}

std::int32_t __fastcall byte_text_metric_0c_005fa870(BffResource* font, void*, const char* text) {
    std::uint16_t wide[4096];
    if (text == nullptr) {
        std::int32_t metric;
        std::memcpy(&metric, font->unknown_0c, sizeof(metric));
        return metric;
    }
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_metric_0c_005fa810(font, nullptr, wide);
}

__declspec(naked) std::int32_t __fastcall text_metric_0e_005fa8c0(BffResource*, void*, const std::uint16_t*) {
    __asm {
        mov eax, [esp + 4]
        sub esp, 01ch
        test eax, eax
        push ebx
        mov ebx, ecx
        jz metric_default
        cmp word ptr [eax], 0
        jz metric_default
        push esi
        mov esi, eax
        mov ax, [eax]
        push edi
        test ax, ax
        mov edi, 0ffff8000h
        jz metric_finish
    metric_next:
        push eax
        lea eax, [esp + 010h]
        push eax
        mov ecx, ebx
        call copy_bff_glyph_005fa1a0
        mov eax, [esp + 01ah]
        cmp ax, di
        jle metric_keep
        mov edi, eax
    metric_keep:
        mov ax, [esi + 2]
        add esi, 2
        test ax, ax
        jnz metric_next
    metric_finish:
        movsx eax, di
        pop edi
        pop esi
        pop ebx
        add esp, 01ch
        ret 4
    metric_default:
        mov eax, [ebx + 010h]
        pop ebx
        add esp, 01ch
        ret 4
    }
}

std::int32_t __fastcall byte_text_metric_0e_005fa920(BffResource* font, void*, const char* text) {
    std::uint16_t wide[4096];
    if (text == nullptr) {
        std::int32_t metric;
        std::memcpy(&metric, font->unknown_0c + 4, sizeof(metric));
        return metric;
    }
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_metric_0e_005fa8c0(font, nullptr, wide);
}

}
