#include "ogl_gamma_control.h"
#include "ogl_first_context.h"
#include "ogl_texture_refresh.h"
#include "ogl_window_display_state.h"

#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
using Word = std::uint32_t;
template<class T> volatile T& field(void* p, Word offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}

void initialize_gamma_frame(volatile Word* frame) {
    auto* receiver = reinterpret_cast<void*>(frame[0]);
    __asm {
        mov edx, frame
        mov ecx, receiver
        fld dword ptr [ogl_upload_one_100653d0]
        fdiv dword ptr [ecx + 0x73]
        fstp dword ptr [edx + 0x618]
    }
    frame[4] = 0;
}

void prepare_gamma_power(volatile Word* frame) {
    __asm {
        mov edx, frame
        fild dword ptr [edx + 0x10]
        fdiv dword ptr [ogl_gamma_divisor_100653d4]
        fst dword ptr [edx + 8]
        fld dword ptr [edx + 0x618]
    }
}

void clamp_gamma_value(volatile Word* frame) {
    __asm {
        mov edx, frame
        mov eax, dword ptr [edx]
        fadd dword ptr [eax + 0x77]
        fmul qword ptr [ogl_gamma_multiplier_10065f40]
        fstp dword ptr [edx + 8]
    }
    Word status;
    __asm {
        mov edx, frame
        fld dword ptr [edx + 8]
        fcomp dword ptr [ogl_image_zero_10065820]
        fnstsw ax
        mov status, eax
    }
    const auto lower = (status >> 8) & 5u;
    if (lower == 1 || lower == 4) frame[2] = 0;
    else {
        __asm {
            mov edx, frame
            fld dword ptr [edx + 8]
            fcomp dword ptr [ogl_gamma_maximum_10065f3c]
            fnstsw ax
            mov status, eax
        }
        if ((status & 0x4100u) == 0) frame[2] = 0x477fff00;
    }
    __asm {
        mov edx, frame
        fld dword ptr [edx + 8]
    }
}

Word append_gamma_value(volatile Word* frame) {
    auto index = frame[4];
    auto value = field<std::uint16_t>(const_cast<Word*>(frame), 6);
    field<std::uint16_t>(const_cast<Word*>(frame), 0x414u + index * 2u) = value;
    index = frame[4];
    value = field<std::uint16_t>(const_cast<Word*>(frame), 6);
    field<std::uint16_t>(const_cast<Word*>(frame), 0x214u + index * 2u) = value;
    index = frame[4];
    value = field<std::uint16_t>(const_cast<Word*>(frame), 6);
    field<std::uint16_t>(const_cast<Word*>(frame), 0x14u + index * 2u) = value;
    frame[4] = frame[4] + 1u;
    return static_cast<std::int32_t>(frame[4]) < 256;
}
}

// rend_ogl.dll 1001497B, 346 bytes. Helpers return before native child calls use the original stack.
__declspec(naked) std::uint32_t __fastcall apply_ogl_gamma_1001497b(void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x61c
        mov dword ptr [ebp - 0x61c], ecx
        mov eax, dword ptr [ebp - 0x61c]
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [ebp - 0x61c]
        call dword ptr [edx + 0x15c]
        and eax, 0xff
        test eax, eax
        jz gamma_done
        mov eax, dword ptr [ogl_configuration_window_10079e8c]
        push eax
        call GetDC
        mov dword ptr [ebp - 0x610], eax
        sub esp, 0x20
        lea eax, [ebp - 0x61c]
        push eax
        call initialize_gamma_frame
        add esp, 0x24
    gamma_loop:
        sub esp, 0x20
        lea eax, [ebp - 0x61c]
        push eax
        call prepare_gamma_power
        add esp, 0x24
        call ogl_x87_power_10059640
        sub esp, 0x20
        lea eax, [ebp - 0x61c]
        push eax
        call clamp_gamma_value
        add esp, 0x24
        call truncate_ogl_x87_10059614
        mov word ptr [ebp - 0x616], ax
        sub esp, 0x20
        lea eax, [ebp - 0x61c]
        push eax
        call append_gamma_value
        add esp, 0x24
        test eax, eax
        jnz gamma_loop
        lea ecx, [ebp - 0x608]
        push ecx
        mov edx, dword ptr [ebp - 0x610]
        push edx
        call SetDeviceGammaRamp
    gamma_done:
        mov esp, ebp
        pop ebp
        ret
    }
}

// rend_ogl.dll 100157E0, four bytes; raw ST0 is not rounded through a C++ local.
__declspec(naked) double __fastcall get_ogl_gamma_100157e0(void*) {
    __asm { fld dword ptr [ecx + 0x73] }
    __asm { ret }
}

// rend_ogl.dll 100157F0, 15 bytes. Preserve the original full incoming float word.
__declspec(naked) std::uint32_t __fastcall set_ogl_gamma_100157f0(void*, void*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [ecx + 0x73], eax
        call apply_ogl_gamma_1001497b
        ret 4
    }
}

// rend_ogl.dll 10015800, four bytes.
__declspec(naked) double __fastcall get_ogl_brightness_10015800(void*) {
    __asm { fld dword ptr [ecx + 0x77] }
    __asm { ret }
}

// rend_ogl.dll 10015810, 15 bytes.
__declspec(naked) std::uint32_t __fastcall set_ogl_brightness_10015810(void*, void*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [ecx + 0x77], eax
        call apply_ogl_gamma_1001497b
        ret 4
    }
}

// rend_ogl.dll 10059640, 25 bytes. ST1 is base; ST0 is exponent.
__declspec(naked) void __cdecl ogl_x87_power_10059640() {
    __asm {
        sub esp, 0x10
        fxch st(1)
        fstp qword ptr [esp]
        fst qword ptr [esp + 8]
        mov eax, dword ptr [esp + 0xc]
        call ogl_x87_power_kernel_10059662
        add esp, 0x10
        ret
    }
}
}
