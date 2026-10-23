#include "coefficient_loader.h"
#include "ai_coefficient_strings.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/series_selection.h"

namespace nr::physics {

using namespace nr2003::core;

PhysicsFloatProfile general_profiles_00b91618[144];
PhysicsFloatProfile track_profiles_00b8fbf8[144];
std::uint8_t track_enabled_00b8fb20[144]{};
float track_overrides_00b93050[144]{};
char track_section_00b915d8[64]{};


// Main 0050EE70, 405 bytes; retain pending arguments and the late public track read.
__declspec(naked) void __cdecl load_ai_coefficients_0050ee70(const char*) {
    __asm {
        xor eax, eax
    ai_loader_0050ee72:
        mov cl, byte ptr [eax + ai_track_prefix_0074b84c]
        mov byte ptr [eax + track_section_00b915d8], cl
        inc eax
        test cl, cl
        jne ai_loader_0050ee72
        push ebx
        push ebp
        push esi
        push edi
        push -0x1
        call series_category_name_0056c0f0
        mov edi, eax
        or ecx, -0x1
        xor eax, eax
        add esp, 0x4
        repne scasb
        not ecx
        sub edi, ecx
        xor ebx, ebx
        mov esi, edi
        mov edx, ecx
        mov edi, offset track_section_00b915d8
        or ecx, -0x1
        repne scasb
        mov ecx, edx
        dec edi
        shr ecx, 0x2
        rep movsd
        mov ecx, edx
        mov ebp, offset track_overrides_00b93050
        and ecx, 0x3
        rep movsb
        mov edi, offset coefficient_records_0074aa70+0x4
        xor esi, esi
    ai_loader_0050eec9:
        mov eax, dword ptr [edi + 0x8]
        mov ecx, dword ptr [edi + 0x4]
        mov edx, dword ptr [edi]
        push 0x2
        push 0x2
        push eax
        mov eax, dword ptr [edi - 0x4]
        push ecx
        push edx
        push eax
        lea ecx, [esi + general_profiles_00b91618]
        call nr2003::core::SeriesProfileValue::initialize_005cfcc6
        fld dword ptr [edi + 0xc]
        mov ecx, dword ptr [edi]
        lea eax, [edi + 0xc]
        fst dword ptr [esi + general_profiles_00b91618+0x26]
        fstp dword ptr [esi + general_profiles_00b91618+0x2a]
        push ecx
        push offset ai_track_section_0074b858
        mov dword ptr [esi + general_profiles_00b91618+0x22], eax
        call compare_strings_006c6530
        add esp, 0x8
        test eax, eax
        jne ai_loader_0050ef58
        mov edx, dword ptr [edi + 0x8]
        mov eax, dword ptr [edi + 0x4]
        mov ecx, dword ptr [edi - 0x4]
        push 0x2
        push 0x2
        push edx
        push eax
        push offset track_section_00b915d8
        push ecx
        lea ecx, [esi + track_profiles_00b8fbf8]
        mov byte ptr [ebx + track_enabled_00b8fb20], 0x1
        mov dword ptr [ebp], 0xcceb79a3
        call nr2003::core::SeriesProfileValue::initialize_005cfcc6
        fld dword ptr [ebp]
        mov dword ptr [esi + track_profiles_00b8fbf8+0x22], ebp
        fst dword ptr [esi + track_profiles_00b8fbf8+0x26]
        fstp dword ptr [esi + track_profiles_00b8fbf8+0x2a]
        jmp ai_loader_0050ef5f
    ai_loader_0050ef58:
        mov byte ptr [ebx + track_enabled_00b8fb20], 0x0
    ai_loader_0050ef5f:
        add esi, 0x2e
        inc ebx
        add ebp, 0x4
        add edi, 0x18
        cmp esi, 0x19e0
        jl ai_loader_0050eec9
        call file_home_directory_005cfd1a
        push eax
        call file_change_directory_005cfd14
        push offset ai_profile_filename_0074b864
        push 0x42
        call load_profile_005cfd26
        call load_category_coefficients_00529b90
        push offset ai_tracks_directory_0074b870
        call file_change_directory_005cfd14
        mov edx, dword ptr [esp + 0x24]
        push edx
        call file_change_directory_005cfd14
        push offset ai_track_filename_0074b878
        push 0x45
        call load_profile_005cfd26
        add esp, 0x1c
        xor esi, esi
        mov ebx, offset coefficient_records_0074aa70+0x10
        xor edi, edi
    ai_loader_0050efbd:
        mov al, byte ptr [esi + track_enabled_00b8fb20]
        test al, al
        je ai_loader_0050efe2
        mov eax, dword ptr [4*esi + track_overrides_00b93050]
        cmp eax, 0xcceb79a3
        je ai_loader_0050efd7
        mov dword ptr [ebx], eax
    ai_loader_0050efd7:
        lea ecx, [edi + track_profiles_00b8fbf8]
        call nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
    ai_loader_0050efe2:
        lea ecx, [edi + general_profiles_00b91618]
        call nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        inc esi
        add ebx, 0x18
        add edi, 0x2e
        cmp esi, 0x90
        jl ai_loader_0050efbd
        pop edi
        pop esi
        pop ebp
        pop ebx
        jmp initialize_pit_lane_profiles_004ffe10
    }
}

}
