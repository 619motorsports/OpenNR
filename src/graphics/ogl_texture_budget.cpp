#include "ogl_texture_budget.h"
#include "ogl_first_context.h"

#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
using Word = std::uint32_t;
template<class T> volatile T& view(std::uint8_t* address) {
    return *reinterpret_cast<volatile T*>(address);
}

void set_budget_from_home(volatile Word* home) {
    Word status;
    __asm {
        mov edx, home
        fld qword ptr [edx]
        fcomp qword ptr [ogl_budget_default_10066160]
    }
    const Word low = home[0];
    const Word high = home[1];
    ogl_budget_scale_10071008[0] = low;
    view<Word*>(ogl_budget_selected_10079f10) = reinterpret_cast<Word*>(ogl_budget_total_10079f14);
    ogl_budget_scale_10071008[1] = high;
    __asm {
        fnstsw ax
        mov status, eax
    }
    const Word default_test = status & 0x4400;
    if (default_test != 0 && default_test != 0x4400) return;
    __asm {
        mov edx, home
        fld qword ptr [edx]
        fcomp qword ptr [ogl_budget_zero_10065720]
        fnstsw ax
        mov status, eax
    }
    if ((status & 0x100) != 0) return;
    __asm {
        mov edx, home
        fld qword ptr [edx]
        fcomp qword ptr [ogl_budget_one_10065728]
        fnstsw ax
        mov status, eax
    }
    const Word upper_test = status & 0x4100;
    if (upper_test == 0 || upper_test == 0x4100) return;
    const Word total = view<Word>(ogl_budget_total_10079f14);
    if (total <= 0x800000) return;
    home[-3] = total;
    home[-2] = 0;
    Word scaled;
    __asm {
        mov edx, home
        fild qword ptr [edx - 0ch]
        fmul qword ptr [edx]
        call truncate_ogl_x87_10059614
        mov scaled, eax
    }
    if (scaled < 0x800000) scaled = 0x800000;
    view<Word>(ogl_budget_scaled_10079f18) = scaled;
    view<Word*>(ogl_budget_selected_10079f10) = reinterpret_cast<Word*>(ogl_budget_scaled_10079f18);
}
}

// rend_ogl.dll 1001A420..1001A4BA. Retain the original public double and 8-byte integer packet.
__declspec(naked) void __fastcall set_ogl_texture_budget_1001a420(void*, void*, double) {
    __asm {
        sub esp, 8
        lea eax, [esp + 0ch]
        push eax
        call set_budget_from_home
        add esp, 0ch
        ret 8
    }
}

// rend_ogl.dll 1001A4C0..1001A4F9. Keep unordered branches and the raw ST0 result.
__declspec(naked) double __fastcall get_ogl_texture_budget_1001a4c0(void*) {
    __asm {
        fld qword ptr [ogl_budget_one_10065728]
        fcomp qword ptr [ogl_budget_scale_10071008]
        fnstsw ax
        test ah, 5
        jp below_upper
        fld qword ptr [ogl_budget_one_10065728]
        ret
    below_upper:
        fld qword ptr [ogl_budget_scale_10071008]
        fld qword ptr [ogl_budget_zero_10065720]
        fcomp st(1)
        fnstsw ax
        and eax, 4100h
        jnz complete
        fstp st(0)
        fld qword ptr [ogl_budget_zero_10065720]
    complete:
        ret
    }
}

// rend_ogl.dll 1001A500..1001A508. The virtual getter retains its complete ST0 result.
__declspec(naked) double __fastcall query_ogl_texture_budget_1001a500(void*) {
    __asm {
        mov eax, [ecx]
        call dword ptr [eax + 0b4h]
        ret
    }
}

// rend_ogl.dll 1001A510..1001A51A. Read the currently selected word.
std::uint32_t __fastcall get_ogl_texture_budget_kib_1001a510(void*) {
    auto* selected = view<Word*>(ogl_budget_selected_10079f10);
    return *static_cast<volatile Word*>(selected) >> 10;
}
}
