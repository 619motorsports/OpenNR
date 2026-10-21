#include "model_drafting.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
namespace drafting_interpolation {
void __fastcall interpolate(volatile std::uint32_t* arguments) {
    auto* table=reinterpret_cast<const std::uint8_t*>(arguments[1]);
    const auto maximum=*reinterpret_cast<const volatile std::uint16_t*>(table+8);
    std::int32_t index;
    __asm {mov eax,table
        mov edx,arguments
        fld dword ptr [edx+8]
        fsub dword ptr [eax]
        fmul dword ptr [eax+4]
        fist dword ptr index}
    if(index<0){__asm fldz
        index=0;
    }else if(index>maximum){
        __asm {mov eax,table
            fild word ptr [eax+8]}
        index=maximum;
    }else {__asm fild dword ptr index}
    __asm fsubp st(1),st(0)
    const auto columns=*reinterpret_cast<const volatile std::uint16_t*>(table+10);
    const std::uint32_t stride=static_cast<std::uint32_t>(columns)*4u;
    auto row=reinterpret_cast<std::uintptr_t>(table)+12u+static_cast<std::uint32_t>(index)*stride;
    auto output=arguments[0];auto remaining=columns;
    while(remaining!=0){
        __asm {mov eax,row
            mov ecx,stride
            fld dword ptr [eax+ecx]
            fsub dword ptr [eax]
            fmul st(0),st(1)
            fadd dword ptr [eax]
            mov edx,output
            fstp dword ptr [edx]}
        row+=4u;output+=4u;remaining=static_cast<std::uint16_t>(remaining-1u);
    }
    __asm fstp st(0)
}
constexpr std::uint32_t coefficient_scale=0x3e924925u;
}
// NR2003.exe 00567818, 113 bytes. Save every native preserved register around the readable loop.
__declspec(naked) void __cdecl interpolate_model_drafting_00567818(void*,const void*,std::uint32_t){__asm {
    push edx
    push ecx
    push ebx
    push eax
    lea ecx,[esp+20]
    call drafting_interpolation::interpolate
    pop eax
    pop ebx
    pop ecx
    pop edx
    ret
}}
// NR2003.exe 005B0230, 90 bytes. The lateral word remains live across interpolation.
__declspec(naked) void __cdecl model_drafting_coefficient_005b0230(std::uint32_t,std::uint32_t){__asm {
    mov eax,[esp+4]
    push eax
    push offset drafting_table_006f7228
    push offset drafting_samples_00e7d274
    call interpolate_model_drafting_00567818
    fld dword ptr [esp+14h]
    fcomp dword ptr [drafting_bands_006f7334+4]
    add esp,0ch
    fnstsw ax
    test ah,5
    jp outer_band
    xor eax,eax
    jmp selected_band
outer_band:
    mov eax,1
selected_band:
    fld dword ptr [esp+8]
    fsub dword ptr [drafting_bands_006f7334+eax*4]
    fld dword ptr [drafting_samples_00e7d274+eax*4+4]
    fsub dword ptr [drafting_samples_00e7d274+eax*4]
    fmulp st(1),st(0)
    fmul dword ptr [drafting_interpolation::coefficient_scale]
    fadd dword ptr [drafting_samples_00e7d274+eax*4]
    ret
}}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
