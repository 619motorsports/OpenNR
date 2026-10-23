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
// Main 00412C60, 12 bytes. The native index is unchecked.
std::uint32_t __cdecl start_finish_flagger_action_00412c60(std::int32_t index) {
    return reinterpret_cast<const volatile std::uint32_t*>(track_section_view_00769668)[index];
}
// Main 00412C70, 7 bytes. Load the original single-precision rate into ST0.
float __cdecl start_finish_flagger_rate_00412c70() {
    return *reinterpret_cast<const volatile float*>(track_section_view_00721740);
}
// Main 00412C90, 7 bytes. Load the original single-precision rate into ST0.
float __cdecl stop_go_flagger_rate_00412c90() {
    return *reinterpret_cast<const volatile float*>(track_section_view_00721744);
}
// Main 00412CA0, 12 bytes. The native index is unchecked.
std::uint32_t __cdecl pit_flagger_action_00412ca0(std::int32_t index) {
    return reinterpret_cast<const volatile std::uint32_t*>(track_section_view_007697c0)[index];
}
// Main 00412CB0, 7 bytes. Load the original single-precision rate into ST0.
float __cdecl pit_flagger_rate_00412cb0() {
    return *reinterpret_cast<const volatile float*>(track_section_view_00721748);
}
// Main 00598270, 460 bytes. Preserve native callback homes.
__declspec(naked) void __fastcall update_start_finish_flagger_00598270(void*, void*, std::uint32_t) {
    __asm {
        push ecx
        push esi
        mov esi, ecx
        push edi
        mov eax, dword ptr [esi + 010h]
        test eax, eax
        je section_label_0059828f
        mov edi, dword ptr [eax]
        call start_finish_flagger_rate_00412c70
        fmul dword ptr [esi + 03fh]
        push ecx
        mov ecx, dword ptr [esi + 010h]
        fstp dword ptr [esp]
        call dword ptr [edi]
    section_label_0059828f:
        mov eax, dword ptr [esi + 020h]
        test eax, eax
        je section_label_005982dd
        push 00h
        call start_finish_flagger_action_00412c60
        mov dword ptr [esp + 0ch], eax
        add esp, 04h
        fild dword ptr [esp + 08h]
        fcomp dword ptr [esi + 03fh]
        fnstsw ax
        test ah, 044h
        jp section_label_005982d4
        cmp word ptr [esi + 03ch], 00h
        jne section_label_005982d4
        mov al, byte ptr [esi + 03eh]
        test al, al
        jne section_label_005982d4
        mov ecx, dword ptr [esi + 020h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov eax, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [eax]
    section_label_005982d4:
        mov ecx, dword ptr [esi + 020h]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
    section_label_005982dd:
        cmp word ptr [esi + 03ch], 00h
        jne section_label_00598334
        mov al, byte ptr [esi + 03eh]
        test al, al
        je section_label_00598334
        push 00h
        call start_finish_flagger_action_00412c60
        mov dword ptr [esp + 0ch], eax
        add esp, 04h
        fild dword ptr [esp + 08h]
        fcomp dword ptr [esi + 03fh]
        fnstsw ax
        test ah, 044h
        jp section_label_00598334
        mov eax, dword ptr [esi + 010h]
        test eax, eax
        je section_label_00598334
        mov edi, dword ptr [eax]
        push 02h
        call start_finish_flagger_action_00412c60
        mov dword ptr [esp + 0ch], eax
        fild dword ptr [esp + 0ch]
        fstp dword ptr [esp + 0ch]
        call start_finish_flagger_rate_00412c70
        fmul dword ptr [esp + 0ch]
        mov ecx, dword ptr [esi + 010h]
        fstp dword ptr [esp]
        call dword ptr [edi]
    section_label_00598334:
        mov ecx, dword ptr [esi + 018h]
        test ecx, ecx
        je section_label_00598436
        mov edx, dword ptr [esi + 014h]
        test edx, edx
        je section_label_00598436
        mov ax, word ptr [esi + 03ch]
        test al, 08h
        je section_label_00598371
        mov edx, dword ptr [track_section_view_00d95670]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax]
        mov ecx, dword ptr [esi + 014h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov eax, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [eax]
    section_label_00598371:
        test al, 010h
        je section_label_00598393
        mov eax, dword ptr [track_section_view_00d95674]
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx]
        mov ecx, dword ptr [esi + 014h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov edx, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [edx]
    section_label_00598393:
        test al, 01h
        je section_label_005983b6
        mov edx, dword ptr [track_section_view_00d95678]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax]
        mov ecx, dword ptr [esi + 014h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov eax, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [eax]
    section_label_005983b6:
        test al, 02h
        je section_label_005983d8
        mov eax, dword ptr [track_section_view_00d9566c]
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx]
        mov ecx, dword ptr [esi + 014h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov edx, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [edx]
    section_label_005983d8:
        push ebx
        mov bl, byte ptr [esi + 03eh]
        test bl, 03h
        pop ebx
        jne section_label_00598418
        test al, 04h
        je section_label_00598405
        mov edx, dword ptr [track_section_view_00d95668]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax]
        mov ecx, dword ptr [esi + 014h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov eax, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [eax]
    section_label_00598405:
        mov eax, dword ptr [edx]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 00h
        add esp, 04h
        mov ecx, edx
        jmp dword ptr [eax]
    section_label_00598418:
        mov eax, dword ptr [track_section_view_00d9567c]
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx]
        mov ecx, dword ptr [esi + 014h]
        pop edi
        pop esi
        mov dword ptr [esp + 08h], 03f800000h
        mov edx, dword ptr [ecx]
        add esp, 04h
        jmp dword ptr [edx]
    section_label_00598436:
        pop edi
        pop esi
        pop ecx
        ret 04h
    }
}
// Main 00598440, 62 bytes. Preserve native callback homes.
__declspec(naked) void __fastcall update_stop_go_flagger_00598440(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        cmp word ptr [esi + 030h], 00h
        jne section_label_0059845e
        mov ecx, dword ptr [esi + 014h]
        test ecx, ecx
        je section_label_0059845e
        mov eax, dword ptr [ecx]
        pop esi
        mov dword ptr [esp + 04h], 00h
        jmp dword ptr [eax]
    section_label_0059845e:
        mov eax, dword ptr [esi + 010h]
        test eax, eax
        je section_label_0059847a
        push edi
        mov edi, dword ptr [eax]
        call stop_go_flagger_rate_00412c90
        fmul dword ptr [esi + 032h]
        push ecx
        mov ecx, dword ptr [esi + 010h]
        fstp dword ptr [esp]
        call dword ptr [edi]
        pop edi
    section_label_0059847a:
        pop esi
        ret 04h
    }
}
// Main 00598480, 212 bytes. Preserve native callback homes.
__declspec(naked) void __fastcall update_pit_flagger_00598480(void*, void*, std::uint32_t) {
    __asm {
        push ecx
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 010h]
        test eax, eax
        je section_label_005984a0
        push edi
        mov edi, dword ptr [eax]
        call pit_flagger_rate_00412cb0
        fmul dword ptr [esi + 03eh]
        push ecx
        mov ecx, dword ptr [esi + 010h]
        fstp dword ptr [esp]
        call dword ptr [edi]
        pop edi
    section_label_005984a0:
        mov eax, dword ptr [esi + 020h]
        test eax, eax
        je section_label_005984e6
        push 00h
        call pit_flagger_action_00412ca0
        mov dword ptr [esp + 08h], eax
        add esp, 04h
        fild dword ptr [esp + 04h]
        fcomp dword ptr [esi + 03eh]
        fnstsw ax
        test ah, 044h
        jp section_label_005984dd
        cmp word ptr [esi + 03ch], 00h
        jne section_label_005984dd
        mov ecx, dword ptr [esi + 020h]
        pop esi
        add esp, 04h
        mov dword ptr [esp + 04h], 03f800000h
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax]
    section_label_005984dd:
        mov ecx, dword ptr [esi + 020h]
        push 00h
        mov edx, dword ptr [ecx]
        call dword ptr [edx]
    section_label_005984e6:
        mov ecx, dword ptr [esi + 018h]
        test ecx, ecx
        je section_label_0059854f
        mov eax, dword ptr [esi + 014h]
        test eax, eax
        je section_label_0059854f
        mov dx, word ptr [esi + 03ch]
        test dl, 04h
        je section_label_0059851b
        mov edx, dword ptr [track_section_view_00d95684]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax]
        mov ecx, dword ptr [esi + 014h]
        pop esi
        add esp, 04h
        mov dword ptr [esp + 04h], 03f800000h
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax]
    section_label_0059851b:
        test dl, 010h
        je section_label_0059853d
        mov eax, dword ptr [track_section_view_00d95688]
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx]
        mov ecx, dword ptr [esi + 014h]
        pop esi
        add esp, 04h
        mov dword ptr [esp + 04h], 03f800000h
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx]
    section_label_0059853d:
        mov edx, dword ptr [eax]
        pop esi
        add esp, 04h
        mov dword ptr [esp + 04h], 00h
        mov ecx, eax
        jmp dword ptr [edx]
    section_label_0059854f:
        pop esi
        pop ecx
        ret 04h
    }
}
// Main 00599460, 4 bytes. This is the complete original table method.
void __fastcall retain_start_finish_flagger_00599460(void* receiver, void*) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    *count = *count + 1;
}
// Main 00599470, 13 bytes. This is the complete original table method.
std::uint8_t __fastcall release_start_finish_flagger_00599470(void* receiver, void*) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    const std::uint32_t next = *count - 1;
    *count = next;
    return static_cast<std::int32_t>(next) <= 0;
}
// Main 00599480, 5 bytes. This is the complete original table method.
std::uint8_t __fastcall query_start_finish_flagger_00599480(void* receiver, void*, std::uint32_t) {
    return 0;
}
// Main 00599490, 5 bytes. This is the complete original table method.
std::uint8_t __fastcall query_aux_start_finish_flagger_00599490(void* receiver, void*, std::uint32_t) {
    return 0;
}
// Main 005994A0, 4 bytes. This is the complete original table method.
void __fastcall retain_stop_go_flagger_005994a0(void* receiver, void*) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    *count = *count + 1;
}
// Main 005994B0, 13 bytes. This is the complete original table method.
std::uint8_t __fastcall release_stop_go_flagger_005994b0(void* receiver, void*) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    const std::uint32_t next = *count - 1;
    *count = next;
    return static_cast<std::int32_t>(next) <= 0;
}
// Main 005994C0, 5 bytes. This is the complete original table method.
std::uint8_t __fastcall query_stop_go_flagger_005994c0(void* receiver, void*, std::uint32_t) {
    return 0;
}
// Main 005994D0, 5 bytes. This is the complete original table method.
std::uint8_t __fastcall query_aux_stop_go_flagger_005994d0(void* receiver, void*, std::uint32_t) {
    return 0;
}
// Main 005994E0, 4 bytes. This is the complete original table method.
void __fastcall retain_pit_flagger_005994e0(void* receiver, void*) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    *count = *count + 1;
}
// Main 005994F0, 13 bytes. This is the complete original table method.
std::uint8_t __fastcall release_pit_flagger_005994f0(void* receiver, void*) {
    auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
    const std::uint32_t next = *count - 1;
    *count = next;
    return static_cast<std::int32_t>(next) <= 0;
}
// Main 00599500, 5 bytes. This is the complete original table method.
std::uint8_t __fastcall query_pit_flagger_00599500(void* receiver, void*, std::uint32_t) {
    return 0;
}
// Main 00599510, 5 bytes. This is the complete original table method.
std::uint8_t __fastcall query_aux_pit_flagger_00599510(void* receiver, void*, std::uint32_t) {
    return 0;
}
}
