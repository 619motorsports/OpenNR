#include "track_sections.h"
namespace nr::physics {
extern "C" void track_section_provider_uninitialize_rts_10012800();
#pragma comment(linker, "/alternatename:_track_section_provider_uninitialize_rts_10012800=?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ")
extern "C" void track_section_provider_initialize_rts_100127b0();
#pragma comment(linker, "/alternatename:_track_section_provider_initialize_rts_100127b0=?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
extern "C" void track_section_provider_memory_free_005cfccc();
#pragma comment(linker, "/alternatename:_track_section_provider_memory_free_005cfccc=?memory_free_005cfccc@core@nr2003@@YAXPAX@Z")
extern "C" void track_section_provider_destroy_rts_10012810();
#pragma comment(linker, "/alternatename:_track_section_provider_destroy_rts_10012810=?destroy_rts_10012810@SeriesProfileValue@core@nr2003@@QAEXXZ")
extern "C" void track_section_provider_mem_allocate_005cfce4();
#pragma comment(linker, "/alternatename:_track_section_provider_mem_allocate_005cfce4=?mem_allocate_005cfce4@menus@nr2003@@YAHPAPAXI@Z")
extern "C" void track_section_provider_load_profile_005cfd26();
#pragma comment(linker, "/alternatename:_track_section_provider_load_profile_005cfd26=?load_profile_005cfd26@core@nr2003@@YAHHPBD@Z")
extern "C" void track_section_provider_snapshot_release_jump_005cff12();
#pragma comment(linker, "/alternatename:_track_section_provider_snapshot_release_jump_005cff12=?snapshot_release_jump_005cff12@network@nr2003@@YA_NPAVPersistentObject@@@Z")
extern "C" void track_section_provider_bind_texture_path_005d3d80();
#pragma comment(linker, "/alternatename:_track_section_provider_bind_texture_path_005d3d80=?bind_texture_path_005d3d80@menus@nr2003@@YAIPBDPAPAX@Z")
extern "C" void track_section_provider_load_track_model_resource_005d3eb0();
#pragma comment(linker, "/alternatename:_track_section_provider_load_track_model_resource_005d3eb0=?load_track_model_resource_005d3eb0@physics@nr@@YAIPBDPCRAXII@Z")
extern "C" void track_section_provider_scan_006c4ac9();
#pragma comment(linker, "/alternatename:_track_section_provider_scan_006c4ac9=?scan_006c4ac9@core@nr2003@@YAHPBD0ZZ")
extern "C" void track_section_provider_copy_n_006c4b00();
#pragma comment(linker, "/alternatename:_track_section_provider_copy_n_006c4b00=?copy_n_006c4b00@core@nr2003@@YAPADPADPBDI@Z")
extern "C" void track_section_provider_register_exit_006c4f40();
#pragma comment(linker, "/alternatename:_track_section_provider_register_exit_006c4f40=?register_exit_006c4f40@core@nr2003@@YAHP6AXXZ@Z")
extern "C" void track_section_provider_format_006c4f81();
#pragma comment(linker, "/alternatename:_track_section_provider_format_006c4f81=?format_006c4f81@core@nr2003@@YAHPADPBDZZ")
extern "C" void track_section_provider_crt_move_006c5390();
#pragma comment(linker, "/alternatename:_track_section_provider_crt_move_006c5390=_crt_move_006c5390")
// Main 00598560, 54 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl release_track_sections_00598560(std::int32_t) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0ch]
        push edi
        call release_start_finish_flagger_005985a0
        add esp, 04h
        xor esi, esi
    section_label_00598571:
        push esi
        push edi
        call release_stop_go_flagger_005986b0
        add esp, 08h
        inc esi
        cmp esi, 02h
        jl section_label_00598571
        xor esi, esi
    section_label_00598583:
        push esi
        push edi
        call release_pit_flagger_00598740
        add esp, 08h
        inc esi
        cmp esi, 02h
        jl section_label_00598583
        pop edi
        pop esi
        ret
    }
}
// Main 005985A0, 28 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl release_start_finish_flagger_005985a0(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 04h]
        test ecx, ecx
        je section_label_005985b7
        mov eax, dword ptr [track_section_view_00d95648]
        test eax, eax
        je section_label_005985b7
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 044h]
    section_label_005985b7:
        jmp clear_start_finish_flagger_005985c0
    }
}
// Main 005985C0, 233 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl clear_start_finish_flagger_005985c0() {
    __asm {
        mov ecx, dword ptr [track_section_view_00d95648]
        push esi
        xor esi, esi
        cmp ecx, esi
        je section_label_005985d2
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_005985d2:
        mov eax, dword ptr [track_section_view_00d95680]
        cmp eax, esi
        je section_label_005985ea
        push eax
        call track_section_provider_memory_free_005cfccc
        add esp, 04h
        mov dword ptr [track_section_view_00d95680], esi
    section_label_005985ea:
        mov ecx, dword ptr [track_section_view_00d95660]
        mov dword ptr [track_section_view_00d95648], esi
        cmp ecx, esi
        mov dword ptr [track_section_view_00d9564c], esi
        mov dword ptr [track_section_view_00d95650], esi
        mov dword ptr [track_section_view_00d95654], esi
        mov dword ptr [track_section_view_00d95658], esi
        mov dword ptr [track_section_view_00d9565c], esi
        je section_label_0059861d
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    section_label_0059861d:
        mov ecx, dword ptr [track_section_view_00d95668]
        mov dword ptr [track_section_view_00d95660], esi
        cmp ecx, esi
        je section_label_00598632
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_00598632:
        mov ecx, dword ptr [track_section_view_00d9566c]
        mov dword ptr [track_section_view_00d95668], esi
        cmp ecx, esi
        je section_label_00598647
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    section_label_00598647:
        mov ecx, dword ptr [track_section_view_00d95678]
        mov dword ptr [track_section_view_00d9566c], esi
        cmp ecx, esi
        je section_label_0059865c
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_0059865c:
        mov ecx, dword ptr [track_section_view_00d9567c]
        mov dword ptr [track_section_view_00d95678], esi
        cmp ecx, esi
        je section_label_00598671
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    section_label_00598671:
        mov ecx, dword ptr [track_section_view_00d95670]
        mov dword ptr [track_section_view_00d9567c], esi
        cmp ecx, esi
        je section_label_00598686
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_00598686:
        mov ecx, dword ptr [track_section_view_00d95674]
        mov dword ptr [track_section_view_00d95670], esi
        cmp ecx, esi
        je section_label_0059869b
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    section_label_0059869b:
        mov dword ptr [track_section_view_00d95674], esi
        mov dword ptr [track_section_view_00d95664], esi
        pop esi
        ret
    }
}
// Main 005986B0, 41 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl release_stop_go_flagger_005986b0(std::uint32_t, std::int32_t) {
    __asm {
        mov ecx, dword ptr [esp + 04h]
        push esi
        mov esi, dword ptr [esp + 0ch]
        test ecx, ecx
        je section_label_005986ce
        mov eax, dword ptr [4*esi + track_section_view_00d954d0]
        test eax, eax
        je section_label_005986ce
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 044h]
    section_label_005986ce:
        push esi
        call clear_stop_go_flagger_005986e0
        add esp, 04h
        pop esi
        ret
    }
}
// Main 005986E0, 82 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl clear_stop_go_flagger_005986e0(std::int32_t) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 08h]
        push edi
        xor edi, edi
        mov ecx, dword ptr [4*esi + track_section_view_00d954d0]
        cmp ecx, edi
        je section_label_005986f8
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_005986f8:
        mov eax, dword ptr [4*esi + track_section_view_00d95528]
        cmp eax, edi
        je section_label_00598713
        push eax
        call track_section_provider_memory_free_005cfccc
        add esp, 04h
        mov dword ptr [4*esi + track_section_view_00d95528], edi
    section_label_00598713:
        mov dword ptr [4*esi + track_section_view_00d954d0], edi
        mov dword ptr [4*esi + track_section_view_00d95530], edi
        mov dword ptr [4*esi + track_section_view_00d954b0], edi
        mov dword ptr [4*esi + track_section_view_00d954fc], edi
        pop edi
        pop esi
        ret
    }
}
// Main 00598740, 41 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl release_pit_flagger_00598740(std::uint32_t, std::int32_t) {
    __asm {
        mov ecx, dword ptr [esp + 04h]
        push esi
        mov esi, dword ptr [esp + 0ch]
        test ecx, ecx
        je section_label_0059875e
        mov eax, dword ptr [4*esi + track_section_view_00d954a4]
        test eax, eax
        je section_label_0059875e
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 044h]
    section_label_0059875e:
        push esi
        call clear_pit_flagger_00598770
        add esp, 04h
        pop esi
        ret
    }
}
// Main 00598770, 168 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl clear_pit_flagger_00598770(std::int32_t) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 08h]
        push edi
        xor edi, edi
        mov ecx, dword ptr [4*esi + track_section_view_00d954a4]
        cmp ecx, edi
        je section_label_00598788
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_00598788:
        mov eax, dword ptr [4*esi + track_section_view_00d954b8]
        cmp eax, edi
        je section_label_005987a3
        push eax
        call track_section_provider_memory_free_005cfccc
        add esp, 04h
        mov dword ptr [4*esi + track_section_view_00d954b8], edi
    section_label_005987a3:
        mov ecx, dword ptr [4*esi + track_section_view_00d9550c]
        mov dword ptr [4*esi + track_section_view_00d954a4], edi
        cmp ecx, edi
        mov dword ptr [4*esi + track_section_view_00d954e8], edi
        mov dword ptr [4*esi + track_section_view_00d954e0], edi
        mov dword ptr [4*esi + track_section_view_00d95504], edi
        mov dword ptr [4*esi + track_section_view_00d954c8], edi
        mov dword ptr [4*esi + track_section_view_00d954d8], edi
        je section_label_005987dd
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    section_label_005987dd:
        mov ecx, dword ptr [track_section_view_00d95684]
        mov dword ptr [4*esi + track_section_view_00d9550c], edi
        cmp ecx, edi
        je section_label_005987f3
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    section_label_005987f3:
        mov ecx, dword ptr [track_section_view_00d95688]
        mov dword ptr [track_section_view_00d95684], edi
        cmp ecx, edi
        je section_label_00598808
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    section_label_00598808:
        mov dword ptr [track_section_view_00d95688], edi
        mov dword ptr [4*esi + track_section_view_00d95514], edi
        pop edi
        pop esi
        ret
    }
}
}
