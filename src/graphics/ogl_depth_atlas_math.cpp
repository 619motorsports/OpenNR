#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 1005DA26, 37 bytes. The native search uses 27 records of eight bytes.
std::uint32_t __cdecl lookup_ogl_math_function_1005da26(std::uint32_t code) {
    auto* table = reinterpret_cast<const volatile std::uint32_t*>(ogl_depth_atlas_view_10072bb8);
    for (std::size_t index = 0; index != 27; ++index)
        if (table[index * 2] == code) return table[index * 2 + 1];
    return 0;
}
// rend_ogl.dll 1005DA4B, 45 bytes.
std::uint32_t __cdecl map_ogl_math_error_1005da4b(std::uint32_t flags) {
    if (flags & 0x20) return 5;
    if (flags & 8) return 1;
    if (flags & 4) return 2;
    if (flags & 1) return 3;
    return (flags & 2) << 1;
}
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 1005A15A, 207 bytes. Saved control-word and native exceptional x87 exits retain their exact frame.
__declspec(naked) double __cdecl floor_ogl_atlas_value_1005a15a(double) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        push ebx
        push esi
        mov esi, 0ffffh
        push esi
        push dword ptr [ogl_depth_atlas_view_10072788]
        call ogl_pow_control_1005dbeb
        fld qword ptr [ebp + 08h]
        pop ecx
        mov ebx, eax
        mov eax, dword ptr [ebp + 0eh]
        pop ecx
        push ecx
        and ax, 07ff0h
        push ecx
        cmp ax, 07ff0h
        fstp qword ptr [esp]
        jne atlas_loc_1005a1e0
        call ogl_pow_special_type_1005dab3
        pop ecx
        test eax, eax
        pop ecx
        jle atlas_loc_1005a1c3
        cmp eax, 02h
        jle atlas_loc_1005a1b5
        cmp eax, 03h
        jne atlas_loc_1005a1c3
        fld qword ptr [ebp + 08h]
        push ebx
        push ecx
        push ecx
        fstp qword ptr [esp]
        push 0bh
        call report_ogl_atlas_math_error_1005d3c0
        add esp, 010h
        jmp atlas_loc_1005a225
    atlas_loc_1005a1b5:
        push esi
        push ebx
        call ogl_pow_control_1005dbeb
        fld qword ptr [ebp + 08h]
        pop ecx
        pop ecx
        jmp atlas_loc_1005a225
    atlas_loc_1005a1c3:
        fld qword ptr [ebp + 08h]
        fadd qword ptr [ogl_divide_threshold_10067400]
        push ebx
        push ecx
        push ecx
        fstp qword ptr [esp]
        fld qword ptr [ebp + 08h]
        push ecx
        push ecx
        fstp qword ptr [esp]
        push 0bh
        push 08h
        jmp atlas_loc_1005a21d
    atlas_loc_1005a1e0:
        call ogl_pow_round_1005da78
        fstp qword ptr [ebp - 08h]
        fld qword ptr [ebp - 08h]
        fcomp qword ptr [ebp + 08h]
        pop ecx
        pop ecx
        fnstsw ax
        sahf
        jne atlas_loc_1005a203
    atlas_loc_1005a1f5:
        push esi
        push ebx
        call ogl_pow_control_1005dbeb
        fld qword ptr [ebp - 08h]
        pop ecx
        pop ecx
        jmp atlas_loc_1005a225
    atlas_loc_1005a203:
        test bl, 020h
        jne atlas_loc_1005a1f5
        fld qword ptr [ebp - 08h]
        push ebx
        push ecx
        push ecx
        fstp qword ptr [esp]
        fld qword ptr [ebp + 08h]
        push ecx
        push ecx
        fstp qword ptr [esp]
        push 0bh
        push 010h
    atlas_loc_1005a21d:
        call dispatch_ogl_atlas_math_error_1005d414
        add esp, 01ch
    atlas_loc_1005a225:
        pop esi
        pop ebx
        leave
        ret
    }
}
// rend_ogl.dll 1005D3C0, 84 bytes. The error path publishes native public double homes to the actual handler chain.
__declspec(naked) double __cdecl report_ogl_atlas_math_error_1005d3c0(std::uint32_t, double, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        cmp dword ptr [ogl_pow_matherr_selector_100750a8], 00h
        jne atlas_loc_1005d3f5
        push dword ptr [ebp + 014h]
        fld qword ptr [ebp + 0ch]
        push ecx
        push ecx
        fstp qword ptr [esp]
        push ecx
        push ecx
        fldz
        fstp qword ptr [esp]
        fld qword ptr [ebp + 0ch]
        push ecx
        push ecx
        fstp qword ptr [esp]
        push dword ptr [ebp + 08h]
        push 01h
        call build_ogl_atlas_math_error_1005d976
        add esp, 024h
        pop ebp
        ret
    atlas_loc_1005d3f5:
        call ogl_error_pointer_100626b5
        push 0ffffh
        mov dword ptr [eax], 021h
        push dword ptr [ebp + 014h]
        call ogl_pow_control_1005dbeb
        fld qword ptr [ebp + 0ch]
        pop ecx
        pop ecx
        pop ebp
        ret
    }
}
// rend_ogl.dll 1005D414, 152 bytes. Native error record aliases, pending x87 result and control-word restoration are observable.
__declspec(naked) double __cdecl dispatch_ogl_atlas_math_error_1005d414(std::uint32_t, std::uint32_t, double, double, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 058h
        push dword ptr [ebp + 020h]
        lea eax, [ebp + 018h]
        push eax
        push dword ptr [ebp + 08h]
        call ogl_pow_handle_masked_1005d75f
        add esp, 0ch
        test eax, eax
        jne atlas_loc_1005d452
        lea eax, [ebp + 018h]
        and dword ptr [ebp - 020h], -02h
        push eax
        lea eax, [ebp + 010h]
        push eax
        lea eax, [ebp + 020h]
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 08h]
        push eax
        lea eax, [ebp - 058h]
        push eax
        call ogl_pow_raise_record_1005d4ac
        add esp, 018h
    atlas_loc_1005d452:
        push dword ptr [ebp + 08h]
        call map_ogl_math_error_1005da4b
        cmp dword ptr [ogl_pow_matherr_selector_100750a8], 00h
        pop ecx
        jne atlas_loc_1005d490
        test eax, eax
        je atlas_loc_1005d490
        push dword ptr [ebp + 020h]
        fld qword ptr [ebp + 018h]
        push ecx
        push ecx
        fstp qword ptr [esp]
        push ecx
        push ecx
        fldz
        fstp qword ptr [esp]
        fld qword ptr [ebp + 010h]
        push ecx
        push ecx
        fstp qword ptr [esp]
        push dword ptr [ebp + 0ch]
        push eax
        call build_ogl_atlas_math_error_1005d976
        add esp, 024h
        leave
        ret
    atlas_loc_1005d490:
        push eax
        call ogl_pow_set_errno_1005d9fe
        mov dword ptr [esp], 0ffffh
        push dword ptr [ebp + 020h]
        call ogl_pow_control_1005dbeb
        fld qword ptr [ebp + 018h]
        pop ecx
        pop ecx
        leave
        ret
    }
}
// rend_ogl.dll 1005D976, 136 bytes. The native error record address and its double/public-word layout cross the actual dispatcher.
__declspec(naked) double __cdecl build_ogl_atlas_math_error_1005d976(std::uint32_t, std::uint32_t, double, double, double, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 020h
        push dword ptr [ebp + 0ch]
        call lookup_ogl_math_function_1005da26
        test eax, eax
        pop ecx
        mov dword ptr [ebp - 01ch], eax
        je atlas_loc_1005d9e1
        mov eax, dword ptr [ebp + 010h]
        push esi
        mov dword ptr [ebp - 018h], eax
        mov eax, dword ptr [ebp + 014h]
        mov dword ptr [ebp - 014h], eax
        mov eax, dword ptr [ebp + 018h]
        mov esi, dword ptr [ebp + 08h]
        mov dword ptr [ebp - 010h], eax
        mov eax, dword ptr [ebp + 01ch]
        push 0ffffh
        push dword ptr [ebp + 028h]
        mov dword ptr [ebp - 0ch], eax
        mov eax, dword ptr [ebp + 020h]
        mov dword ptr [ebp - 020h], esi
        mov dword ptr [ebp - 08h], eax
        mov eax, dword ptr [ebp + 024h]
        mov dword ptr [ebp - 04h], eax
        call ogl_pow_control_1005dbeb
        lea eax, [ebp - 020h]
        push eax
        call ogl_pow_default_matherr_100626c7
        add esp, 0ch
        test eax, eax
        jne atlas_loc_1005d9db
        push esi
        call ogl_pow_set_errno_1005d9fe
        pop ecx
    atlas_loc_1005d9db:
        fld qword ptr [ebp - 08h]
        pop esi
        leave
        ret
    atlas_loc_1005d9e1:
        push 0ffffh
        push dword ptr [ebp + 028h]
        call ogl_pow_control_1005dbeb
        push dword ptr [ebp + 08h]
        call ogl_pow_set_errno_1005d9fe
        fld qword ptr [ebp + 020h]
        add esp, 0ch
        leave
        ret
    }
}
// END SELECTED NATIVE FRAMES
}
