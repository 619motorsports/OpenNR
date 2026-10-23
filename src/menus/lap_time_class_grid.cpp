#include "lap_time_class.h"
namespace nr2003::menus {
// Main 00543A40, 123 bytes. Keep native published words and raw results.
__declspec(naked) double __fastcall lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40(void* , void*, std::uint32_t , std::uint32_t ) {
    __asm {
        sub esp, 08h
        push ebx
        mov ebx, dword ptr [esp + 014h]
        push esi
        push edi
        cmp ebx, 01h
        mov edi, ecx
        jl lap_label_00543aac
        cmp ebx, dword ptr [edi + 04h]
        jge lap_label_00543aac
        mov esi, dword ptr [esp + 018h]
        push ebx
        push esi
        call lap_class_provider_005438c0
        test al, al
        jne lap_label_00543aac
        mov ecx, dword ptr [edi + 08h]
        mov eax, dword ptr [edi + 0ch]
        shl esi, cl
        add esi, ebx
        lea ecx, [eax + 4*esi]
        mov eax, dword ptr [eax + 4*esi - 04h]
        mov ecx, dword ptr [ecx]
        and eax, 0fffffffh
        and ecx, 0fffffffh
        test eax, eax
        je lap_label_00543aac
        test ecx, ecx
        je lap_label_00543aac
        sub ecx, eax
        mov dword ptr [esp + 010h], 00h
        mov dword ptr [esp + 0ch], ecx
        pop edi
        fild qword ptr [esp + 08h]
        pop esi
        pop ebx
        fmul qword ptr [lap_class_data_006ed098]
        add esp, 08h
        ret 08h
    lap_label_00543aac:
        fld qword ptr [lap_class_data_006ea4b8]
        pop edi
        pop esi
        pop ebx
        add esp, 08h
        ret 08h
    }
}
}
