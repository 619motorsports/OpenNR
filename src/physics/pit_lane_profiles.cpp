#include "profile_dependencies.h"
#include "pit_lane_strings.h"
#include "core/crt_startup.h"

namespace nr::physics {

using namespace nr2003::core;

static PhysicsFloatProfile* pit_profile(unsigned index) {
    return reinterpret_cast<PhysicsFloatProfile*>(pit_lane_profile_storage_00b6f560 + index * 0x2E);
}

// Main 004FFE10, 255 bytes; retain the formatter varargs and registration homes.
__declspec(naked) void __cdecl initialize_pit_lane_profiles_004ffe10() {
    __asm {
        mov al, byte ptr [pit_lane_construction_00b6f468]
        sub esp, 0x8
        push ebx
        xor ebx, ebx
        test al, 0x1
        jne pit_004ffe5c
        or al, 0x1
        mov ecx, 0x1e
        mov byte ptr [pit_lane_construction_00b6f468], al
        mov eax, offset pit_lane_profile_storage_00b6f560+0xc
        mov edx, offset float_profile_table_006ed6e8
    pit_004ffe35:
        mov dword ptr [eax - 0x4], ebx
        mov dword ptr [eax], ebx
        mov dword ptr [eax + 0x4], ebx
        mov byte ptr [eax + 0x10], bl
        mov byte ptr [eax + 0x11], bl
        mov dword ptr [eax + 0x12], ebx
        mov dword ptr [eax - 0xc], edx
        add eax, 0x2e
        dec ecx
        jne pit_004ffe35
        push offset destroy_pit_lane_profiles_004fff10
        call register_exit_006c4f40
        add esp, 0x4
    pit_004ffe5c:
        cmp byte ptr [pit_lane_initialized_00b6fac8], bl
        jne pit_004ffefb
        push ebp
        push esi
        push edi
        mov dword ptr [esp + 0x10], ebx
        mov esi, offset pit_lane_profile_storage_00b6f560+0x22
        mov ebp, offset pit_lane_sections_00b6f508
        mov dword ptr [esp + 0x14], offset pit_lane_records_00b6f480+0x4
    pit_004ffe81:
        mov eax, dword ptr [esp + 0x10]
        push eax
        push offset pit_lane_format_00748ee8
        push ebp
        call format_006c4f81
        mov ebx, dword ptr [esp + 0x20]
        add esp, 0xc
        mov edi, offset pit_lane_parameters_00748d80+0xc
    pit_004ffe9d:
        mov edx, dword ptr [edi]
        mov eax, dword ptr [edi - 0x4]
        mov ecx, dword ptr [edi + 0x4]
        push 0x2
        push 0x2
        push edx
        push eax
        mov dword ptr [ebx], ecx
        push ebp
        push 0x45
        lea ecx, [esi - 0x22]
        call SeriesProfileValue::initialize_005cfcc6
        fld dword ptr [ebx]
        mov dword ptr [esi], ebx
        add edi, 0x18
        fst dword ptr [esi + 0x4]
        fstp dword ptr [esi + 0x8]
        add ebx, 0x4
        add esi, 0x2e
        cmp edi, offset pit_lane_parameters_00748d80+0x174
        jl pit_004ffe9d
        mov eax, dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x10]
        add eax, 0x40
        inc ebx
        add ebp, 0x20
        cmp eax, offset pit_lane_records_00b6f480+0x84
        mov dword ptr [esp + 0x10], ebx
        mov dword ptr [esp + 0x14], eax
        jl pit_004ffe81
        pop edi
        pop esi
        mov byte ptr [pit_lane_initialized_00b6fac8], 0x1
        pop ebp
    pit_004ffefb:
        push offset pit_lane_filename_00748ef4
        push 0x45
        call load_profile_005cfd26
        add esp, 0x8
        pop ebx
        add esp, 0x8
        ret
    }
}

// NR2003.exe 0x004FFF10 through 0x004FFF2B.
void __cdecl destroy_pit_lane_profiles_004fff10() {
    for (unsigned index = 30; index != 0; --index) {
        pit_profile(index - 1)->base.destroy_005cfcd2();
    }
}

}
