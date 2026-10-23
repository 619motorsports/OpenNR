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
// Main 00412640, 45 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl initialize_flagger_profile_objects_00412640() {
    __asm {
        mov eax, offset track_section_view_00766b7c
        mov edx, 014h
        xor ecx, ecx
    section_label_0041264c:
        mov dword ptr [eax - 04h], ecx
        mov dword ptr [eax], ecx
        mov dword ptr [eax + 04h], ecx
        mov byte ptr [eax + 010h], cl
        mov byte ptr [eax + 011h], cl
        mov dword ptr [eax + 012h], ecx
        mov dword ptr [eax - 0ch], offset season_name_profile_table_006ec8a4
        add eax, 0226h
        dec edx
        jne section_label_0041264c
        ret
    }
}
// Main 00412670, 12 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl register_flagger_profile_destruction_00412670() {
    __asm {
        push offset destroy_flagger_profile_objects_00412680
        call track_section_provider_register_exit_006c4f40
        pop ecx
        ret
    }
}
// Main 00412680, 31 bytes. Preserve native callback homes.
__declspec(naked) void __cdecl destroy_flagger_profile_objects_00412680() {
    __asm {
        push esi
        push edi
        mov esi, offset track_section_view_00769668
        mov edi, 014h
    section_label_0041268c:
        sub esi, 0226h
        mov ecx, esi
        call track_section_provider_destroy_rts_10012810
        dec edi
        jne section_label_0041268c
        pop edi
        pop esi
        ret
    }
}
// Main 004126A0, 17 bytes. Clear the original 1,280-word scratch range.
void __cdecl clear_flagger_profile_buffer_004126a0() {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(track_section_view_007698d8);
    for (std::uint32_t i = 0; i < 0x500; ++i) words[i] = 0;
}
// Main 004126C0, 616 bytes. Preserve native callback homes.
__declspec(naked) std::uint8_t __cdecl load_start_finish_flagger_profile_004126c0() {
    __asm {
        sub esp, 08h
        push ebx
        push esi
        push edi
        call clear_flagger_profile_buffer_004126a0
        mov edi, offset track_section_view_007698d8
        mov ebx, offset track_section_view_0072175c
        mov esi, offset track_section_view_00766b96
    section_label_004126da:
        mov eax, dword ptr [ebx]
        push 02h
        push 02h
        push 00h
        push eax
        push offset track_section_view_00721764
        push 069h
        lea ecx, [esi - 026h]
        call track_section_provider_initialize_rts_100127b0
        push 0100h
        push edi
        push esi
        mov dword ptr [esi - 04h], edi
        call track_section_provider_copy_n_006c4b00
        push 0100h
        lea ecx, [esi + 0100h]
        push esi
        push ecx
        call track_section_provider_copy_n_006c4b00
        add esi, 0226h
        add esp, 018h
        add ebx, 04h
        add edi, 0100h
        cmp esi, offset track_section_view_00766fe2
        jl section_label_004126da
        push offset track_section_view_00721770
        push 069h
        call track_section_provider_load_profile_005cfd26
        add esp, 08h
        mov edi, eax
        mov esi, offset track_section_view_00766b70
    section_label_00412743:
        mov ecx, esi
        call track_section_provider_uninitialize_rts_10012800
        add esi, 0226h
        cmp esi, offset track_section_view_00766fbc
        jl section_label_00412743
        test edi, edi
        jne section_label_00412765
        pop edi
        pop esi
        xor al, al
        pop ebx
        add esp, 08h
        ret
    section_label_00412765:
        mov al, byte ptr [track_section_view_007698d8]
        test al, al
        je section_label_0041279e
        mov edi, offset track_section_view_007698d8
        or ecx, -01h
        xor eax, eax
        mov edx, dword ptr [track_section_view_00721780]
        repne scasb
        mov al, byte ptr [track_section_view_00721784]
        dec edi
        mov dword ptr [edi], edx
        mov byte ptr [edi + 04h], al
        xor eax, eax
    section_label_0041278d:
        mov cl, byte ptr [eax + track_section_view_007698d8]
        mov byte ptr [eax + track_section_view_00769690], cl
        inc eax
        test cl, cl
        jne section_label_0041278d
    section_label_0041279e:
        mov al, byte ptr [track_section_view_007699d8]
        test al, al
        je section_label_004127d6
        mov edi, offset track_section_view_007699d8
        or ecx, -01h
        xor eax, eax
        mov dl, byte ptr [track_section_view_0072178c]
        repne scasb
        mov ecx, dword ptr [track_section_view_00721788]
        dec edi
        mov dword ptr [edi], ecx
        mov byte ptr [edi + 04h], dl
    section_label_004127c5:
        mov cl, byte ptr [eax + track_section_view_007699d8]
        mov byte ptr [eax + track_section_view_007697d8], cl
        inc eax
        test cl, cl
        jne section_label_004127c5
    section_label_004127d6:
        mov al, byte ptr [track_section_view_00769690]
        test al, al
        jne section_label_004127ec
        mov al, byte ptr [track_section_view_007697d8]
        test al, al
        je section_label_0041291f
    section_label_004127ec:
        push ebp
        call clear_flagger_profile_buffer_004126a0
        xor ebp, ebp
        mov ebx, offset track_section_view_007698d8
        mov edi, offset track_section_view_007668e8
        mov esi, offset track_section_view_00766b96
    section_label_00412803:
        push ebp
        push offset track_section_view_00721790
        push edi
        call track_section_provider_format_006c4f81
        add esp, 0ch
        lea ecx, [esi - 026h]
        push 02h
        push 02h
        push 00h
        push edi
        push offset track_section_view_0072179c
        push 069h
        call track_section_provider_initialize_rts_100127b0
        push 0100h
        push ebx
        push esi
        mov dword ptr [esi - 04h], ebx
        call track_section_provider_copy_n_006c4b00
        push 0100h
        lea eax, [esi + 0100h]
        push esi
        push eax
        call track_section_provider_copy_n_006c4b00
        add esp, 018h
        add esi, 0226h
        inc ebp
        add edi, 020h
        add ebx, 0100h
        cmp esi, offset track_section_view_0076968e
        jl section_label_00412803
        push offset track_section_view_007217a8
        push 069h
        call track_section_provider_load_profile_005cfd26
        add esp, 08h
        mov edi, eax
        mov esi, offset track_section_view_00766b70
        pop ebp
    section_label_0041287b:
        mov ecx, esi
        call track_section_provider_uninitialize_rts_10012800
        add esi, 0226h
        cmp esi, offset track_section_view_00769668
        jl section_label_0041287b
        test edi, edi
        jne section_label_0041289d
        pop edi
        pop esi
        xor al, al
        pop ebx
        add esp, 08h
        ret
    section_label_0041289d:
        xor esi, esi
    section_label_0041289f:
        mov eax, esi
        lea ecx, [esp + 010h]
        lea edx, [esp + 0ch]
        push ecx
        shl eax, 08h
        push edx
        add eax, offset track_section_view_007698d8
        push offset track_section_view_007217b8
        push eax
        call track_section_provider_scan_006c4ac9
        add esp, 010h
        cmp eax, 02h
        jne section_label_0041291f
        test esi, esi
        jne section_label_004128d6
        mov ecx, dword ptr [esp + 0ch]
        mov dword ptr [track_section_view_00769668], ecx
        jmp section_label_00412919
    section_label_004128d6:
        cmp esi, 01h
        jne section_label_004128e7
        mov edx, dword ptr [esp + 010h]
        mov dword ptr [track_section_view_0076966c], edx
        jmp section_label_00412919
    section_label_004128e7:
        cmp esi, 02h
        jne section_label_00412901
        mov eax, dword ptr [esp + 0ch]
        mov ecx, dword ptr [esp + 010h]
        mov dword ptr [track_section_view_00769670], eax
        mov dword ptr [track_section_view_00769674], ecx
        jmp section_label_00412919
    section_label_00412901:
        cmp esi, 09h
        jne section_label_00412919
        mov edx, dword ptr [esp + 0ch]
        mov eax, dword ptr [esp + 010h]
        mov dword ptr [track_section_view_00769678], edx
        mov dword ptr [track_section_view_0076967c], eax
    section_label_00412919:
        inc esi
        cmp esi, 014h
        jl section_label_0041289f
    section_label_0041291f:
        pop edi
        pop esi
        mov al, 01h
        pop ebx
        add esp, 08h
        ret
    }
}
// Main 00412930, 340 bytes. Preserve native callback homes.
__declspec(naked) std::uint8_t __cdecl load_stop_go_flagger_profile_00412930() {
    __asm {
        sub esp, 08h
        push ebx
        push ebp
        push esi
        push edi
        call clear_flagger_profile_buffer_004126a0
        xor ebp, ebp
        mov ebx, offset track_section_view_007698d8
        mov edi, offset track_section_view_007668e8
        mov esi, offset track_section_view_00766b96
    section_label_0041294d:
        push ebp
        push offset track_section_view_007217c0
        push edi
        call track_section_provider_format_006c4f81
        add esp, 0ch
        lea ecx, [esi - 026h]
        push 02h
        push 02h
        push 00h
        push edi
        push offset track_section_view_007217cc
        push 069h
        call track_section_provider_initialize_rts_100127b0
        push 0100h
        push ebx
        push esi
        mov dword ptr [esi - 04h], ebx
        call track_section_provider_copy_n_006c4b00
        push 0100h
        lea eax, [esi + 0100h]
        push esi
        push eax
        call track_section_provider_copy_n_006c4b00
        add esp, 018h
        add esi, 0226h
        inc ebp
        add edi, 020h
        add ebx, 0100h
        cmp esi, offset track_section_view_0076968e
        jl section_label_0041294d
        push offset track_section_view_007217d8
        push 069h
        call track_section_provider_load_profile_005cfd26
        add esp, 08h
        mov edi, eax
        mov esi, offset track_section_view_00766b70
    section_label_004129c4:
        mov ecx, esi
        call track_section_provider_uninitialize_rts_10012800
        add esi, 0226h
        cmp esi, offset track_section_view_00769668
        jl section_label_004129c4
        test edi, edi
        jne section_label_004129e7
        pop edi
        pop esi
        pop ebp
        xor al, al
        pop ebx
        add esp, 08h
        ret
    section_label_004129e7:
        xor esi, esi
    section_label_004129e9:
        mov eax, esi
        lea ecx, [esp + 014h]
        lea edx, [esp + 010h]
        push ecx
        shl eax, 08h
        push edx
        add eax, offset track_section_view_007698d8
        push offset track_section_view_007217e8
        push eax
        call track_section_provider_scan_006c4ac9
        add esp, 010h
        cmp eax, 02h
        jne section_label_00412a7a
        cmp esi, 03h
        ja section_label_00412a70
        jmp dword ptr [4*esi + track_section_view_00412a84]
        mov ecx, dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697a0], ecx
        mov dword ptr [track_section_view_007697a4], edx
        jmp section_label_00412a70
        mov eax, dword ptr [esp + 010h]
        mov ecx, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697a8], eax
        mov dword ptr [track_section_view_007697ac], ecx
        jmp section_label_00412a70
        mov edx, dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697b0], edx
        mov dword ptr [track_section_view_007697b4], eax
        jmp section_label_00412a70
        mov ecx, dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697b8], ecx
        mov dword ptr [track_section_view_007697bc], edx
    section_label_00412a70:
        inc esi
        cmp esi, 014h
        jl section_label_004129e9
    section_label_00412a7a:
        pop edi
        pop esi
        pop ebp
        mov al, 01h
        pop ebx
        add esp, 08h
        ret
    }
}
// Main 00412AA0, 315 bytes. Preserve native callback homes.
__declspec(naked) std::uint8_t __cdecl load_pit_flagger_profile_00412aa0() {
    __asm {
        sub esp, 08h
        push ebx
        push ebp
        push esi
        push edi
        call clear_flagger_profile_buffer_004126a0
        xor ebp, ebp
        mov ebx, offset track_section_view_007698d8
        mov edi, offset track_section_view_007668e8
        mov esi, offset track_section_view_00766b96
    section_label_00412abd:
        push ebp
        push offset track_section_view_007217f0
        push edi
        call track_section_provider_format_006c4f81
        add esp, 0ch
        lea ecx, [esi - 026h]
        push 02h
        push 02h
        push 00h
        push edi
        push offset track_section_view_007217fc
        push 069h
        call track_section_provider_initialize_rts_100127b0
        push 0100h
        push ebx
        push esi
        mov dword ptr [esi - 04h], ebx
        call track_section_provider_copy_n_006c4b00
        push 0100h
        lea eax, [esi + 0100h]
        push esi
        push eax
        call track_section_provider_copy_n_006c4b00
        add esp, 018h
        add esi, 0226h
        inc ebp
        add edi, 020h
        add ebx, 0100h
        cmp esi, offset track_section_view_0076968e
        jl section_label_00412abd
        push offset track_section_view_00721808
        push 069h
        call track_section_provider_load_profile_005cfd26
        add esp, 08h
        mov edi, eax
        mov esi, offset track_section_view_00766b70
    section_label_00412b34:
        mov ecx, esi
        call track_section_provider_uninitialize_rts_10012800
        add esi, 0226h
        cmp esi, offset track_section_view_00769668
        jl section_label_00412b34
        test edi, edi
        jne section_label_00412b57
        pop edi
        pop esi
        pop ebp
        xor al, al
        pop ebx
        add esp, 08h
        ret
    section_label_00412b57:
        xor esi, esi
    section_label_00412b59:
        mov eax, esi
        lea ecx, [esp + 014h]
        lea edx, [esp + 010h]
        push ecx
        shl eax, 08h
        push edx
        add eax, offset track_section_view_007698d8
        push offset track_section_view_00721818
        push eax
        call track_section_provider_scan_006c4ac9
        add esp, 010h
        cmp eax, 02h
        jne section_label_00412bd1
        mov eax, esi
        sub eax, 00h
        je section_label_00412bb8
        dec eax
        je section_label_00412ba3
        dec eax
        jne section_label_00412bcb
        mov ecx, dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697d0], ecx
        mov dword ptr [track_section_view_007697d4], edx
        jmp section_label_00412bcb
    section_label_00412ba3:
        mov eax, dword ptr [esp + 010h]
        mov ecx, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697c8], eax
        mov dword ptr [track_section_view_007697cc], ecx
        jmp section_label_00412bcb
    section_label_00412bb8:
        mov edx, dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 014h]
        mov dword ptr [track_section_view_007697c0], edx
        mov dword ptr [track_section_view_007697c4], eax
    section_label_00412bcb:
        inc esi
        cmp esi, 014h
        jl section_label_00412b59
    section_label_00412bd1:
        pop edi
        pop esi
        pop ebp
        mov al, 01h
        pop ebx
        add esp, 08h
        ret
    }
}
// Main 00412BE0, 33 bytes. Each loader publishes its result in AL.
std::uint8_t __cdecl initialize_flagger_profiles_00412be0() {
    return load_start_finish_flagger_profile_004126c0() &&
           load_stop_go_flagger_profile_00412930() &&
           load_pit_flagger_profile_00412aa0();
}
// Main 00412C10, 68 bytes. Copy bytes forward, including the terminator.
std::uint32_t __cdecl copy_flagger_model_name_00412c10(std::int32_t kind, char* output) {
    const volatile std::uint8_t* source = nullptr;
    if (kind == 1) source = track_section_view_00769690;
    else if (kind == 2) source = track_section_view_007697d8;
    if (source) {
        auto* destination = reinterpret_cast<volatile std::uint8_t*>(output);
        std::uint8_t value;
        do { value = *source++; *destination++ = value; } while (value);
    }
    return 1;
}
}
