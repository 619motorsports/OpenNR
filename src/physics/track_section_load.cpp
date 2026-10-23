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
// Main 00598820, 255 bytes. Preserve native callback homes.
__declspec(naked) std::uint32_t __cdecl initialize_track_sections_00598820(const void*) {
    __asm {
        call initialize_flagger_profiles_00412be0
        test al, al
        jne section_label_0059882c
        xor eax, eax
        ret
    section_label_0059882c:
        mov eax, dword ptr [track_section_view_00d95648]
        test eax, eax
        je section_label_0059883f
        push 00h
        call release_start_finish_flagger_005985a0
        add esp, 04h
    section_label_0059883f:
        push esi
        push edi
        xor esi, esi
    section_label_00598843:
        mov eax, dword ptr [4*esi + track_section_view_00d954d0]
        test eax, eax
        je section_label_00598859
        push esi
        push 00h
        call release_stop_go_flagger_005986b0
        add esp, 08h
    section_label_00598859:
        inc esi
        cmp esi, 02h
        jl section_label_00598843
        xor esi, esi
    section_label_00598861:
        mov eax, dword ptr [4*esi + track_section_view_00d954a4]
        test eax, eax
        je section_label_00598877
        push esi
        push 00h
        call release_pit_flagger_00598740
        add esp, 08h
    section_label_00598877:
        inc esi
        cmp esi, 02h
        jl section_label_00598861
        mov edi, dword ptr [esp + 0ch]
        xor esi, esi
        mov eax, dword ptr [edi + 014h]
        test eax, eax
        jle section_label_00598917
    section_label_0059888e:
        mov eax, dword ptr [edi + 018h]
        mov eax, dword ptr [eax + 4*esi]
        test eax, eax
        je section_label_0059890d
        mov ecx, dword ptr [eax + 050h]
        test ecx, ecx
        je section_label_0059890d
        push eax
        call recognize_start_finish_flagger_00598920
        add esp, 04h
        test eax, eax
        jne section_label_005988d2
        mov ecx, dword ptr [edi + 018h]
        mov edx, dword ptr [ecx + 4*esi]
        push edx
        call recognize_stop_go_flagger_00598c70
        add esp, 04h
        test eax, eax
        jne section_label_005988d2
        mov eax, dword ptr [edi + 018h]
        mov ecx, dword ptr [eax + 4*esi]
        push ecx
        call recognize_pit_flagger_00598e20
        add esp, 04h
        test eax, eax
        je section_label_0059890d
    section_label_005988d2:
        mov edx, dword ptr [edi + 018h]
        mov eax, dword ptr [edx + 4*esi]
        push eax
        call track_section_provider_snapshot_release_jump_005cff12
        mov eax, dword ptr [edi + 014h]
        add esp, 04h
        lea ecx, [eax - 01h]
        cmp esi, ecx
        jge section_label_00598908
        mov ecx, dword ptr [edi + 018h]
        lea edx, [esi + 01h]
        sub eax, edx
        shl eax, 02h
        push eax
        lea eax, [ecx + 4*esi + 04h]
        lea ecx, [ecx + 4*esi]
        push eax
        push ecx
        call track_section_provider_crt_move_006c5390
        add esp, 0ch
    section_label_00598908:
        dec dword ptr [edi + 014h]
        jmp section_label_0059890e
    section_label_0059890d:
        inc esi
    section_label_0059890e:
        cmp esi, dword ptr [edi + 014h]
        jl section_label_0059888e
    section_label_00598917:
        pop edi
        mov eax, 01h
        pop esi
        ret
    }
}
// Main 00598920, 848 bytes. Preserve native callback homes.
__declspec(naked) std::uint32_t __cdecl recognize_start_finish_flagger_00598920(const void*) {
    __asm {
        sub esp, 08ch
        lea eax, [esp + 0ch]
        push ebx
        push esi
        push edi
        push eax
        push 01h
        call copy_flagger_model_name_00412c10
        mov edi, dword ptr [esp + 0a4h]
        add esp, 08h
        xor ebx, ebx
        test eax, eax
        je section_label_0059897c
        mov ecx, dword ptr [edi + 050h]
        lea esi, [esp + 018h]
        mov eax, dword ptr [ecx + 0ch]
    section_label_0059894f:
        mov dl, byte ptr [eax]
        mov cl, dl
        cmp dl, byte ptr [esi]
        jne section_label_00598973
        cmp cl, bl
        je section_label_0059896f
        mov dl, byte ptr [eax + 01h]
        mov cl, dl
        cmp dl, byte ptr [esi + 01h]
        jne section_label_00598973
        add eax, 02h
        add esi, 02h
        cmp cl, bl
        jne section_label_0059894f
    section_label_0059896f:
        xor eax, eax
        jmp section_label_00598978
    section_label_00598973:
        sbb eax, eax
        sbb eax, -01h
    section_label_00598978:
        cmp eax, ebx
        je section_label_005989ce
    section_label_0059897c:
        lea eax, [esp + 018h]
        push eax
        push 02h
        call copy_flagger_model_name_00412c10
        add esp, 08h
        test eax, eax
        je section_label_00598c64
        mov ecx, dword ptr [edi + 050h]
        lea esi, [esp + 018h]
        mov eax, dword ptr [ecx + 0ch]
    section_label_0059899d:
        mov dl, byte ptr [eax]
        mov cl, dl
        cmp dl, byte ptr [esi]
        jne section_label_005989c1
        cmp cl, bl
        je section_label_005989bd
        mov dl, byte ptr [eax + 01h]
        mov cl, dl
        cmp dl, byte ptr [esi + 01h]
        jne section_label_005989c1
        add eax, 02h
        add esi, 02h
        cmp cl, bl
        jne section_label_0059899d
    section_label_005989bd:
        xor eax, eax
        jmp section_label_005989c6
    section_label_005989c1:
        sbb eax, eax
        sbb eax, -01h
    section_label_005989c6:
        cmp eax, ebx
        jne section_label_00598c64
    section_label_005989ce:
        push ebx
        push ebx
        lea eax, [esp + 020h]
        push offset track_section_view_00d95648
        push eax
        call track_section_provider_load_track_model_resource_005d3eb0
        add esp, 010h
        cmp eax, 01h
        jne section_label_00598c64
        push offset track_section_view_00d95678
        push offset track_section_view_00750c34
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_00598c5f
        push offset track_section_view_00d95668
        push offset track_section_view_00750c48
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_00598c5f
        push offset track_section_view_00d95670
        push offset track_section_view_00750c58
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_00598c5f
        push offset track_section_view_00d95674
        push offset track_section_view_00750c68
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_00598c5f
        push offset track_section_view_00d9566c
        push offset track_section_view_00750c78
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_00598c5f
        push offset track_section_view_00d9567c
        push offset track_section_view_00750c88
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_00598c5f
        mov ecx, dword ptr [track_section_view_00d95648]
        push offset track_section_view_00d95664
        push ebx
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 01ch]
        cmp eax, 01h
        jne section_label_00598c5f
        mov ecx, dword ptr [track_section_view_00d95648]
        push offset track_section_view_00d9564c
        push offset track_section_view_00750c98
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598ac8
        mov ecx, dword ptr [track_section_view_00d9564c]
        push ebx
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598ace
    section_label_00598ac8:
        mov dword ptr [track_section_view_00d9564c], ebx
    section_label_00598ace:
        mov ecx, dword ptr [track_section_view_00d95648]
        push offset track_section_view_00d95650
        push offset track_section_view_00750ca4
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598af5
        mov ecx, dword ptr [track_section_view_00d95650]
        push ebx
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598afb
    section_label_00598af5:
        mov dword ptr [track_section_view_00d95650], ebx
    section_label_00598afb:
        mov ecx, dword ptr [track_section_view_00d95648]
        push offset track_section_view_00d95658
        push offset track_section_view_00750cc4
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598b22
        mov ecx, dword ptr [track_section_view_00d95658]
        push ebx
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598b28
    section_label_00598b22:
        mov dword ptr [track_section_view_00d95658], ebx
    section_label_00598b28:
        mov ecx, dword ptr [track_section_view_00d95648]
        push offset track_section_view_00d95654
        push offset track_section_view_00750ce0
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598b4f
        mov ecx, dword ptr [track_section_view_00d95654]
        push ebx
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598b55
    section_label_00598b4f:
        mov dword ptr [track_section_view_00d95654], ebx
    section_label_00598b55:
        mov ecx, dword ptr [track_section_view_00d95648]
        push offset track_section_view_00d9565c
        push offset track_section_view_00750ce8
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 028h]
        cmp eax, 01h
        jne section_label_00598b8c
        mov ecx, dword ptr [track_section_view_00d9565c]
        push offset track_section_view_00d95660
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
        cmp eax, 01h
        je section_label_00598b92
        mov dword ptr [track_section_view_00d95660], ebx
        jmp section_label_00598b92
    section_label_00598b8c:
        mov dword ptr [track_section_view_00d9565c], ebx
    section_label_00598b92:
        lea eax, [esp + 0ch]
        push 043h
        push eax
        call track_section_provider_mem_allocate_005cfce4
        add esp, 08h
        test eax, eax
        je section_label_00598c59
        mov eax, dword ptr [esp + 0ch]
        cmp eax, ebx
        je section_label_00598c59
        fld qword ptr [edi + 034h]
        fld qword ptr [edi + 02ch]
        fld qword ptr [edi + 024h]
        fld qword ptr [edi + 01ch]
        fld qword ptr [edi + 014h]
        fld qword ptr [edi + 0ch]
        mov ecx, dword ptr [track_section_view_00d95658]
        mov edx, dword ptr [track_section_view_00d95654]
        mov esi, dword ptr [track_section_view_00d9565c]
        mov edi, dword ptr [track_section_view_00d95650]
        mov ebx, dword ptr [track_section_view_00d9564c]
        push ebp
        mov ebp, dword ptr [track_section_view_00d95648]
        mov dword ptr [esp + 018h], ebp
        mov ebp, dword ptr [track_section_view_00d95664]
        fstp dword ptr [eax + 024h]
        mov dword ptr [esp + 014h], ebp
        mov ebp, eax
        fstp dword ptr [eax + 028h]
        mov dword ptr [ebp], offset track_section_view_006f6d5c
        mov ebp, dword ptr [esp + 014h]
        fstp dword ptr [eax + 02ch]
        mov dword ptr [eax + 0ch], ebp
        mov ebp, dword ptr [esp + 018h]
        fstp dword ptr [eax + 030h]
        mov dword ptr [eax], offset track_section_view_006f6d48
        mov dword ptr [eax + 08h], ebp
        fstp dword ptr [eax + 034h]
        mov dword ptr [eax + 010h], ebx
        mov dword ptr [eax + 014h], edi
        fstp dword ptr [eax + 038h]
        mov dword ptr [eax + 018h], esi
        mov dword ptr [eax + 01ch], edx
        mov dword ptr [eax + 020h], ecx
        mov ecx, dword ptr [track_section_view_00d95648]
        mov dword ptr [track_section_view_00d95680], eax
        pop ebp
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0ch]
        pop edi
        pop esi
        mov eax, 01h
        pop ebx
        add esp, 08ch
        ret
    section_label_00598c59:
        mov dword ptr [track_section_view_00d95680], ebx
    section_label_00598c5f:
        call clear_start_finish_flagger_005985c0
    section_label_00598c64:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        add esp, 08ch
        ret
    }
}
// Main 00598C70, 428 bytes. Preserve native callback homes.
__declspec(naked) std::uint32_t __cdecl recognize_stop_go_flagger_00598c70(const void*) {
    __asm {
        sub esp, 090h
        mov ecx, 015h
        xor edx, edx
        push ebx
        mov ebx, dword ptr [esp + 098h]
        push ebp
        push esi
        mov eax, dword ptr [ebx + 050h]
        push edi
        mov edi, offset track_section_view_00750d04
        mov eax, dword ptr [eax + 0ch]
        mov esi, eax
        rep cmpsb
        jne section_label_00598cae
        xor eax, eax
    section_label_00598c9b:
        mov cl, byte ptr [eax + track_section_view_00750d1c]
        mov byte ptr [esp + eax + 020h], cl
        inc eax
        test cl, cl
        jne section_label_00598c9b
        xor ebp, ebp
        jmp section_label_00598cd8
    section_label_00598cae:
        mov esi, eax
        mov edi, offset track_section_view_00750d34
        mov ecx, 015h
        xor eax, eax
        rep cmpsb
        jne section_label_00598e0f
    section_label_00598cc4:
        mov cl, byte ptr [eax + track_section_view_00750d4c]
        mov byte ptr [esp + eax + 020h], cl
        inc eax
        test cl, cl
        jne section_label_00598cc4
        mov ebp, 01h
    section_label_00598cd8:
        lea esi, [4*ebp + track_section_view_00d954d0]
        push 00h
        push 00h
        lea ecx, [esp + 028h]
        push esi
        push ecx
        mov dword ptr [esp + 020h], ebp
        call track_section_provider_load_track_model_resource_005d3eb0
        add esp, 010h
        cmp eax, 01h
        jne section_label_00598e0f
        mov ecx, dword ptr [esi]
        lea eax, [4*ebp + track_section_view_00d954fc]
        push eax
        push 00h
        mov edx, dword ptr [ecx]
        mov dword ptr [esp + 020h], eax
        call dword ptr [edx + 01ch]
        cmp eax, 01h
        jne section_label_00598e06
        mov ecx, dword ptr [esi]
        lea edi, [4*ebp + track_section_view_00d95530]
        push edi
        push offset track_section_view_00750d64
        mov eax, dword ptr [ecx]
        mov dword ptr [esp + 01ch], edi
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598d43
        mov ecx, dword ptr [edi]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598d49
    section_label_00598d43:
        mov dword ptr [edi], 00h
    section_label_00598d49:
        mov ecx, dword ptr [esi]
        lea edi, [4*ebp + track_section_view_00d954b0]
        push edi
        push offset track_section_view_00750d70
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598d6c
        mov ecx, dword ptr [edi]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598d72
    section_label_00598d6c:
        mov dword ptr [edi], 00h
    section_label_00598d72:
        lea eax, [esp + 01ch]
        push 036h
        push eax
        call track_section_provider_mem_allocate_005cfce4
        add esp, 08h
        test eax, eax
        je section_label_00598ddf
        mov eax, dword ptr [esp + 01ch]
        test eax, eax
        je section_label_00598ddf
        fld qword ptr [ebx + 034h]
        fld qword ptr [ebx + 02ch]
        fld qword ptr [ebx + 024h]
        fld qword ptr [ebx + 01ch]
        fld qword ptr [ebx + 014h]
        fld qword ptr [ebx + 0ch]
        mov ecx, dword ptr [esp + 014h]
        mov ebx, dword ptr [esp + 018h]
        mov edi, dword ptr [edi]
        mov edx, dword ptr [esi]
        mov ecx, dword ptr [ecx]
        mov ebx, dword ptr [ebx]
        fstp dword ptr [eax + 018h]
        mov ebp, dword ptr [esp + 010h]
        mov dword ptr [eax], offset track_section_view_006f6d5c
        fstp dword ptr [eax + 01ch]
        mov dword ptr [eax], offset track_section_view_006f6d64
        mov dword ptr [eax + 0ch], ebx
        fstp dword ptr [eax + 020h]
        mov dword ptr [eax + 08h], edx
        mov dword ptr [eax + 010h], ecx
        fstp dword ptr [eax + 024h]
        mov dword ptr [eax + 014h], edi
        fstp dword ptr [eax + 028h]
        fstp dword ptr [eax + 02ch]
        jmp section_label_00598de1
    section_label_00598ddf:
        xor eax, eax
    section_label_00598de1:
        test eax, eax
        mov dword ptr [4*ebp + track_section_view_00d95528], eax
        je section_label_00598e06
        mov esi, dword ptr [esi]
        push eax
        mov ecx, esi
        mov edx, dword ptr [esi]
        call dword ptr [edx + 0ch]
        pop edi
        pop esi
        pop ebp
        mov eax, 01h
        pop ebx
        add esp, 090h
        ret
    section_label_00598e06:
        push ebp
        call clear_stop_go_flagger_005986e0
        add esp, 04h
    section_label_00598e0f:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 090h
        ret
    }
}
// Main 00598E20, 733 bytes. Preserve native callback homes.
__declspec(naked) std::uint32_t __cdecl recognize_pit_flagger_00598e20(const void*) {
    __asm {
        sub esp, 098h
        mov ecx, 012h
        xor edx, edx
        push ebx
        mov ebx, dword ptr [esp + 0a0h]
        push esi
        push edi
        mov eax, dword ptr [ebx + 050h]
        mov edi, offset track_section_view_00750d78
        mov eax, dword ptr [eax + 0ch]
        mov esi, eax
        rep cmpsb
        jne section_label_00598e5d
        xor eax, eax
    section_label_00598e4a:
        mov cl, byte ptr [eax + track_section_view_00750d8c]
        mov byte ptr [esp + eax + 024h], cl
        inc eax
        test cl, cl
        jne section_label_00598e4a
        xor edi, edi
        jmp section_label_00598e87
    section_label_00598e5d:
        mov esi, eax
        mov edi, offset track_section_view_00750da0
        mov ecx, 012h
        xor eax, eax
        rep cmpsb
        jne section_label_005990f1
    section_label_00598e73:
        mov cl, byte ptr [eax + track_section_view_00750db4]
        mov byte ptr [esp + eax + 024h], cl
        inc eax
        test cl, cl
        jne section_label_00598e73
        mov edi, 01h
    section_label_00598e87:
        lea esi, [4*edi + track_section_view_00d954a4]
        push 00h
        push 00h
        lea ecx, [esp + 02ch]
        push esi
        push ecx
        mov dword ptr [esp + 020h], edi
        call track_section_provider_load_track_model_resource_005d3eb0
        add esp, 010h
        cmp eax, 01h
        jne section_label_005990f1
        mov eax, dword ptr [track_section_view_00d95684]
        test eax, eax
        jne section_label_00598ed0
        push offset track_section_view_00d95684
        push offset track_section_view_00750dc8
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_005990e8
    section_label_00598ed0:
        mov eax, dword ptr [track_section_view_00d95688]
        test eax, eax
        jne section_label_00598ef3
        push offset track_section_view_00d95688
        push offset track_section_view_00750dd8
        call track_section_provider_bind_texture_path_005d3d80
        add esp, 08h
        test eax, eax
        je section_label_005990e8
    section_label_00598ef3:
        mov ecx, dword ptr [esi]
        lea eax, [4*edi + track_section_view_00d95514]
        push eax
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 01ch]
        cmp eax, 01h
        jne section_label_005990e8
        mov ecx, dword ptr [esi]
        push ebp
        lea ebp, [4*edi + track_section_view_00d954e8]
        mov eax, dword ptr [ecx]
        push ebp
        push offset track_section_view_00750de8
        mov dword ptr [esp + 024h], ebp
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598f36
        mov ecx, dword ptr [ebp]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598f3d
    section_label_00598f36:
        mov dword ptr [ebp], 00h
    section_label_00598f3d:
        mov ecx, dword ptr [esi]
        lea ebp, [4*edi + track_section_view_00d954e0]
        push ebp
        push offset track_section_view_00750df4
        mov eax, dword ptr [ecx]
        mov dword ptr [esp + 020h], ebp
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598f65
        mov ecx, dword ptr [ebp]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598f6c
    section_label_00598f65:
        mov dword ptr [ebp], 00h
    section_label_00598f6c:
        mov ecx, dword ptr [esi]
        lea ebp, [4*edi + track_section_view_00d954c8]
        push ebp
        push offset track_section_view_00750e14
        mov eax, dword ptr [ecx]
        mov dword ptr [esp + 02ch], ebp
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598f94
        mov ecx, dword ptr [ebp]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598f9b
    section_label_00598f94:
        mov dword ptr [ebp], 00h
    section_label_00598f9b:
        mov ecx, dword ptr [esi]
        lea ebp, [4*edi + track_section_view_00d95504]
        push ebp
        push offset track_section_view_00750e34
        mov eax, dword ptr [ecx]
        mov dword ptr [esp + 018h], ebp
        call dword ptr [eax + 024h]
        cmp eax, 01h
        jne section_label_00598fc3
        mov ecx, dword ptr [ebp]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
        jmp section_label_00598fca
    section_label_00598fc3:
        mov dword ptr [ebp], 00h
    section_label_00598fca:
        mov ecx, dword ptr [esi]
        lea ebp, [4*edi + track_section_view_00d954d8]
        push ebp
        push offset track_section_view_00750e3c
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 028h]
        cmp eax, 01h
        jne section_label_00599005
        mov ecx, dword ptr [ebp]
        lea eax, [4*edi + track_section_view_00d9550c]
        push eax
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
        cmp eax, 01h
        je section_label_0059900c
        mov dword ptr [4*edi + track_section_view_00d9550c], 00h
        jmp section_label_0059900c
    section_label_00599005:
        mov dword ptr [ebp], 00h
    section_label_0059900c:
        lea eax, [esp + 020h]
        push 042h
        push eax
        call track_section_provider_mem_allocate_005cfce4
        add esp, 08h
        test eax, eax
        je section_label_005990c1
        mov eax, dword ptr [esp + 020h]
        test eax, eax
        je section_label_005990c1
        fld qword ptr [ebx + 034h]
        fld qword ptr [ebx + 02ch]
        mov edi, dword ptr [ebp]
        mov ebp, dword ptr [esp + 01ch]
        fld qword ptr [ebx + 024h]
        fld qword ptr [ebx + 01ch]
        mov ebp, dword ptr [ebp]
        mov edx, dword ptr [esp + 010h]
        fld qword ptr [ebx + 014h]
        fld qword ptr [ebx + 0ch]
        mov ebx, dword ptr [esp + 018h]
        mov ecx, dword ptr [esp + 024h]
        mov dword ptr [esp + 010h], ebp
        mov ebp, dword ptr [esi]
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov ebx, dword ptr [ebx]
        mov dword ptr [esp + 018h], ebp
        mov ebp, dword ptr [esp + 014h]
        lea ebp, [4*ebp + track_section_view_00d95514]
        mov ebp, dword ptr [ebp]
        mov dword ptr [eax + 018h], edi
        fstp dword ptr [eax + 024h]
        mov dword ptr [esp + 01ch], ebp
        mov ebp, eax
        fstp dword ptr [eax + 028h]
        mov dword ptr [ebp], offset track_section_view_006f6d5c
        mov ebp, dword ptr [esp + 01ch]
        fstp dword ptr [eax + 02ch]
        mov edi, dword ptr [esp + 014h]
        mov dword ptr [eax + 0ch], ebp
        fstp dword ptr [eax + 030h]
        mov ebp, dword ptr [esp + 018h]
        mov dword ptr [eax], offset track_section_view_006f6d78
        fstp dword ptr [eax + 034h]
        mov dword ptr [eax + 08h], ebp
        mov ebp, dword ptr [esp + 010h]
        fstp dword ptr [eax + 038h]
        mov dword ptr [eax + 010h], ebp
        mov dword ptr [eax + 014h], ebx
        mov dword ptr [eax + 01ch], edx
        mov dword ptr [eax + 020h], ecx
        jmp section_label_005990c3
    section_label_005990c1:
        xor eax, eax
    section_label_005990c3:
        test eax, eax
        mov dword ptr [4*edi + track_section_view_00d954b8], eax
        pop ebp
        je section_label_005990e8
        mov esi, dword ptr [esi]
        push eax
        mov ecx, esi
        mov edx, dword ptr [esi]
        call dword ptr [edx + 0ch]
        pop edi
        pop esi
        mov eax, 01h
        pop ebx
        add esp, 098h
        ret
    section_label_005990e8:
        push edi
        call clear_pit_flagger_00598770
        add esp, 04h
    section_label_005990f1:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        add esp, 098h
        ret
    }
}
}
