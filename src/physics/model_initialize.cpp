#include "model_initialize.h"
#include "network/socket_service.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {

using nr2003::network::task_rate_005f7c50;

alignas(4) unsigned char model_aux_records_00b32e20[48][0x32C] = {};
float model_task_step_00b32e18 = 0.0f;
float model_task_rate_00b32e1c = 0.0f;
static const float one = 1.0f;

// NR2003.exe 0x005f5f80.
__declspec(naked) void __cdecl set_model_aux_value_005f5f80(void* object) {
    __asm {
        mov eax, [esp + 4]
        mov dword ptr [eax + 01a0h], 1
        ret
    }
}

// NR2003.exe 0x0059fa90.
__declspec(naked) void __fastcall initialize_model_aux_0059fa90(void* record) {
    __asm {
        xor eax, eax
        mov dword ptr [ecx + 0278h], 03f800000h
        mov [ecx + 0c8h], eax
        mov [ecx + 0320h], eax
        mov [ecx + 031ch], eax
        mov [ecx + 0324h], eax
        mov [ecx + 0268h], eax
        add ecx, 0cch
        push ecx
        call set_model_aux_value_005f5f80
        pop ecx
        ret
    }
}

// NR2003.exe 0x004f5990.
__declspec(naked) void __cdecl initialize_model_records_004f5990() {
    __asm {
        push ecx
        push ebx
        push esi
        xor ebx, ebx
        push edi
        xor ecx, ecx
        lea eax, model_records_00acca30 + 01182h
    model_loop:
        mov byte ptr [eax - 0be8h], bl
        mov byte ptr [eax], bl
        mov [eax - 0bd0h], ecx
        mov [eax + 020dh], ebx
        add eax, 02214h
        inc ecx
        cmp ecx, 48
        jl model_loop
        call task_rate_005f7c50
        mov [esp + 0ch], eax
        xor edi, edi
        fild dword ptr [esp + 0ch]
        lea esi, model_aux_records_00b32e20 + 0270h
        mov ebx, 48
        fstp model_task_rate_00b32e1c
        fld one
        fdiv model_task_rate_00b32e1c
        fstp model_task_step_00b32e18
    aux_loop:
        lea ecx, [esi - 0270h]
        call initialize_model_aux_0059fa90
        mov [esi], edi
        mov dword ptr [esi + 0b8h], 5000
        inc edi
        add esi, 032ch
        dec ebx
        jne aux_loop
        pop edi
        pop esi
        pop ebx
        pop ecx
        ret
    }
}

}
