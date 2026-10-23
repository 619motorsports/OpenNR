#include "profile_dependencies.h"

namespace nr::physics {

using nr2003::core::SeriesProfileValue;
using nr2003::core::load_profile_005cfd26;

// Main 00529B90, 224 bytes; retain the two published stack profiles and registration homes.
__declspec(naked) void __cdecl load_category_coefficients_00529b90() {
    __asm {
        sub esp, 0x5c
        push ebx
        push ebp
        push esi
        push edi
        mov edi, offset category_coefficients_00bd79e0
        mov ebx, offset category_sections_0071e840
    category_00529ba1:
        lea eax, [esp + 0x1c]
        mov ecx, 0x2
    category_00529baa:
        xor edx, edx
        mov dword ptr [eax - 0xc], offset float_profile_table_006ed6e8
        mov dword ptr [eax - 0x4], edx
        mov dword ptr [eax], edx
        mov dword ptr [eax + 0x4], edx
        mov byte ptr [eax + 0x10], dl
        mov byte ptr [eax + 0x11], dl
        mov dword ptr [eax + 0x12], edx
        add eax, 0x2e
        dec ecx
        jne category_00529baa
        mov ebp, offset category_coefficient_indices_0074bc14
        lea esi, [esp + 0x32]
    category_00529bd3:
        mov eax, dword ptr [ebp]
        push 0x2
        push 0x2
        lea eax, [eax + 2*eax]
        shl eax, 0x3
        mov ecx, dword ptr [eax + coefficient_records_0074aa70+12]
        mov edx, dword ptr [eax + coefficient_records_0074aa70+8]
        fld dword ptr [eax + coefficient_records_0074aa70+16]
        mov eax, dword ptr [ebx]
        push ecx
        push edx
        push eax
        fstp dword ptr [edi]
        push 0x48
        lea ecx, [esi - 0x22]
        call SeriesProfileValue::initialize_005cfcc6
        fld dword ptr [edi]
        mov dword ptr [esi], edi
        add ebp, 0x4
        fst dword ptr [esi + 0x4]
        fstp dword ptr [esi + 0x8]
        add esi, 0x2e
        add edi, 0x4
        cmp ebp, offset category_coefficient_indices_0074bc14+8
        jl category_00529bd3
        push offset category_profile_filename_0074bcc8
        push 0x48
        call load_profile_005cfd26
        add esp, 0x8
        lea esi, [esp + 0x10]
        mov ebp, 0x2
    category_00529c36:
        mov ecx, esi
        call SeriesProfileValue::uninitialize_005cfcc0
        add esi, 0x2e
        dec ebp
        jne category_00529c36
        lea esi, [esp + 0x6c]
        mov ebp, 0x2
    category_00529c4c:
        sub esi, 0x2e
        mov ecx, esi
        call SeriesProfileValue::destroy_005cfcd2
        dec ebp
        jne category_00529c4c
        add ebx, 0x4
        cmp ebx, offset category_sections_0071e840+20
        jl category_00529ba1
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x5c
        ret
    }
}

}
