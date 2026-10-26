#include "model_damage_totals.h"

#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {

static const float minimum_scale = 0.5f;
static const float secondary_value = 2.0f;

#pragma runtime_checks("", off)

// Main 004F5970, 27 bytes. Address arithmetic wraps at 32 bits.
__declspec(noinline) unsigned char* __cdecl get_model_record_004f5970(int index) {
    const auto base=reinterpret_cast<std::uint32_t>(model_records_00acca30);
    return reinterpret_cast<unsigned char*>(base+static_cast<std::uint32_t>(index)*0x2214u);
}

// Main 00567610, 19 bytes. Keep the actual record lookup call.
__declspec(noinline) unsigned char* __cdecl get_model_damage_00567610(int index) {
    const auto record=reinterpret_cast<std::uint32_t>(get_model_record_004f5970(index));
    return reinterpret_cast<unsigned char*>(record+0x1327u);
}

#pragma runtime_checks("", restore)

// NR2003.exe 0x004101c0. Each iteration stores both totals as floats.
__declspec(naked) void __cdecl model_damage_totals_004101c0(void*, float*, float*) {
    __asm {
        push ebx
        push ebp
        push esi
        mov esi, [esp + 014h]
        push edi
        mov edi, [esp + 01ch]
        mov dword ptr [esi], 0
        mov dword ptr [edi], 0
        call get_damage_scale_00547ec0
        fst dword ptr [esp + 018h]
        fcomp minimum_scale
        fnstsw ax
        test ah, 5
        jp scale_ready
        mov dword ptr [esp + 018h], 03f000000h
    scale_ready:
        mov ebx, [esp + 014h]
        mov eax, [ebx + 05b2h]
        push eax
        call get_model_damage_00567610
        mov ecx, [ebx + 058ah]
        add esp, 4
        lea ebp, [eax + 010h]
        mov dword ptr [esp + 01ch], 11
        mov edx, [ecx + 0138h]
        mov ecx, [ecx + 013ch]
        lea ebx, [edx + 4]
        sub edx, ecx
    coefficient_loop:
        fld dword ptr [ebp]
        fcom secondary_value
        fnstsw ax
        test ah, 044h
        jp weighted_value
        fstp st(0)
        fld dword ptr [ebx]
        fadd dword ptr [esi]
        fstp dword ptr [esi]
        fld dword ptr [ecx + 4]
        jmp store_second
    weighted_value:
        fld st(0)
        fmul dword ptr [edx + ecx]
        fadd dword ptr [esi]
        fstp dword ptr [esi]
        fmul dword ptr [ecx]
    store_second:
        fadd dword ptr [edi]
        mov eax, [esp + 01ch]
        add ebp, 4
        add ebx, 8
        add ecx, 8
        dec eax
        fstp dword ptr [edi]
        mov [esp + 01ch], eax
        jne coefficient_loop
        fld dword ptr [esp + 018h]
        fmul dword ptr [esi]
        fstp dword ptr [esi]
        fld dword ptr [esp + 018h]
        fmul dword ptr [edi]
        fstp dword ptr [edi]
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
}

}
