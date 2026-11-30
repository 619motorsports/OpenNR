#include "model_drafting.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define DRAFTING_NAMESPACE nr2003::server
#define DRAFTING_INTERPOLATE interpolate_model_drafting_00567328
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005afd40
#define DRAFTING_TABLE drafting_table_006f6228
#define DRAFTING_BANDS drafting_bands_006f6334
#define DRAFTING_SAMPLES drafting_samples_00e7c2e4
#else
#define DRAFTING_NAMESPACE nr::physics
#define DRAFTING_INTERPOLATE interpolate_model_drafting_00567818
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005b0230
#define DRAFTING_TABLE drafting_table_006f7228
#define DRAFTING_BANDS drafting_bands_006f7334
#define DRAFTING_SAMPLES drafting_samples_00e7d274
#endif

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace DRAFTING_NAMESPACE {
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
#if defined(NR2003_SERVER_FOREGROUND)
// The Server's 006F4350 comparison operand is separate from the band origins.
constexpr std::uint32_t coefficient_threshold_006f4350=0x40600000u;
#endif
constexpr std::uint32_t coefficient_scale=0x3e924925u;
}
// Main 00567818 / Server 00567328, 113 bytes. Preserve the native register contract.
__declspec(naked) void __cdecl DRAFTING_INTERPOLATE(void*,const void*,std::uint32_t){__asm {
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
// Main 005B0230 / Server 005AFD40, 90 bytes. Interpolation writes only the first
// two sample words; the outer band's second sample comes from the image zero state.
__declspec(naked) void __cdecl DRAFTING_COEFFICIENT(std::uint32_t,std::uint32_t){__asm {
    mov eax,[esp+4]
    push eax
    push offset DRAFTING_TABLE
    push offset DRAFTING_SAMPLES
    call DRAFTING_INTERPOLATE
    fld dword ptr [esp+14h]
#if defined(NR2003_SERVER_FOREGROUND)
    fcomp dword ptr [drafting_interpolation::coefficient_threshold_006f4350]
#else
    fcomp dword ptr [DRAFTING_BANDS+4]
#endif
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
    fsub dword ptr [DRAFTING_BANDS+eax*4]
    fld dword ptr [DRAFTING_SAMPLES+eax*4+4]
    fsub dword ptr [DRAFTING_SAMPLES+eax*4]
    fmulp st(1),st(0)
    fmul dword ptr [drafting_interpolation::coefficient_scale]
    fadd dword ptr [DRAFTING_SAMPLES+eax*4]
    ret
}}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
