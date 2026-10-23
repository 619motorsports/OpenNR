#pragma runtime_checks("", off)
#include "background_state_update.h"
#include "crt_heap_startup.h"
#include "game_background.h"
#include "game_server_track_updates.h"
#include "task_scheduler.h"
#include "profile_series.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_external.h"
#include "network/session_result_archive.h"
#include "physics/rts_persistent_archive_lifecycle.h"
#include "physics/rts_persistent_transfer.h"
#include "physics/rts_archive_hash_insert.h"

namespace nr2003::core {
// Main 0059B830, 491 bytes. Keep the native frame and published words.
__declspec(naked) void __thiscall BackgroundStateUpdateView::update_archive_0059b830() {
    __asm {
        mov eax, 0403ch
        call crt_stack_probe_006c5af0
        push ebx
        push esi
        mov esi, ecx
        xor ebx, ebx
        push edi
        cmp byte ptr [esi], bl
        je branch_0059b8d3
        call file_home_directory_005cfd1a
        push eax
        call file_change_directory_005cfd14
        add esp, 04h
        test eax, eax
        je branch_0059ba11
        mov ecx, 01000h
        xor eax, eax
        lea edi, [esp + 01fh]
        mov dword ptr [esp + 010h], ebx
        mov byte ptr [esp + 014h], bl
        mov dword ptr [esp + 015h], ebx
        mov byte ptr [esp + 019h], bl
        mov byte ptr [esp + 01ah], 01h
        mov dword ptr [esp + 01bh], 01h
        rep stosd
        lea ecx, [esp + 0401fh]
        call BackgroundArchiveTreeView::initialize_first_0059d380
        lea ecx, [esp + 04033h]
        call BackgroundArchiveTreeView::initialize_second_0059d430
        mov eax, dword ptr [esi + 03h]
        push 01h
        push eax
        lea ecx, [esp + 018h]
        call nr::physics::RtsArchiveLifecycle::open_name_10001b60
        cmp eax, 01h
        jne branch_0059b9ca
        lea ecx, [esp + 010h]
        push ecx
        mov ecx, esi
        call BackgroundStateUpdateView::write_objects_0059bc50
        lea ecx, [esp + 010h]
        call nr::physics::RtsArchiveLifecycle::close_10001cb0
        jmp branch_0059b9c3
    branch_0059b8d3:
        cmp byte ptr [esi + 01h], bl
        je branch_0059ba11
        cmp byte ptr [esi + 02h], bl
        jne branch_0059ba11
        call file_home_directory_005cfd1a
        push eax
        call file_change_directory_005cfd14
        add esp, 04h
        test eax, eax
        je branch_0059ba11
        mov ecx, 01000h
        xor eax, eax
        lea edi, [esp + 01fh]
        mov dword ptr [esp + 010h], ebx
        mov byte ptr [esp + 014h], bl
        mov dword ptr [esp + 015h], ebx
        mov byte ptr [esp + 019h], bl
        mov byte ptr [esp + 01ah], 01h
        mov dword ptr [esp + 01bh], 01h
        rep stosd
        lea ecx, [esp + 0401fh]
        call BackgroundArchiveTreeView::initialize_first_0059d380
        lea ecx, [esp + 04033h]
        call BackgroundArchiveTreeView::initialize_second_0059d430
        mov edx, dword ptr [esi + 03h]
        push ebx
        push edx
        lea ecx, [esp + 018h]
        call nr::physics::RtsArchiveLifecycle::open_name_10001b60
        cmp eax, 01h
        jne branch_0059b9ca
    branch_0059b950:
        lea eax, [esp + 0ch]
        lea ecx, [esp + 010h]
        push eax
        mov dword ptr [esp + 010h], ebx
        call nr::physics::rts_archive_transfer_persistent_10002000
        cmp eax, 01h
        je branch_0059b950
        lea ecx, [esp + 010h]
        mov byte ptr [esi + 02h], 01h
        call nr::physics::RtsArchiveLifecycle::close_10001cb0
        mov eax, dword ptr [esi + 07h]
        cmp eax, ebx
        je branch_0059b9c3
        lea edi, [eax + 08h]
        call background_configuration_0055a680
        push eax
        mov ecx, edi
        call BackgroundTrackCompareView::matches_0056e810
        test al, al
        je branch_0059b9c3
        mov ecx, dword ptr [game_background_context_00c08194]
        push ebx
        push 0d3h
        push ecx
        call network::matching_context_transfer_005c37f0
        add esp, 0ch
        test al, al
        jne branch_0059b9c3
        mov edx, dword ptr [game_background_context_00c08194]
        push ebx
        push ebx
        push ebx
        push 0d3h
        push edx
        call network::submit_external_transfer_005c3760
        add esp, 014h
        test eax, eax
        jne branch_0059b9ca
    branch_0059b9c3:
        mov ecx, esi
        call BackgroundStateUpdateView::clear_0059bae0
    branch_0059b9ca:
        cmp byte ptr [esp + 019h], bl
        je branch_0059b9d9
        lea ecx, [esp + 010h]
        call nr::physics::RtsArchiveLifecycle::close_10001cb0
    branch_0059b9d9:
        lea ecx, [esp + 01fh]
        call nr::physics::RtsArchiveHashView::free_table_100022f0
        cmp dword ptr [esp + 0403fh], ebx
        je branch_0059b9f7
        lea ecx, [esp + 04033h]
        call BackgroundArchiveTreeView::clear_second_0059d3a0
    branch_0059b9f7:
        lea ecx, [esp + 0401fh]
        mov dword ptr [esp + 04033h], ebx
        mov dword ptr [esp + 0403fh], ebx
        call BackgroundArchiveTreeView::clear_first_0059ceb0
    branch_0059ba11:
        pop edi
        pop esi
        pop ebx
        add esp, 0403ch
        ret
    }
}

// Main 0059BA20, 29 bytes. Keep the native frame and published words.
__declspec(naked) void __thiscall BackgroundStateUpdateView::update_phase_0059ba20() {
    __asm {
        push esi
        mov esi, ecx
        call game_background_phase_0055a5a0
        sub eax, 03h
        je branch_0059ba3b
        dec eax
        je branch_0059ba3b
        dec eax
        jne branch_0059ba3b
        mov ecx, esi
        pop esi
        jmp BackgroundStateUpdateView::update_archive_0059b830
    branch_0059ba3b:
        pop esi
        ret
    }
}

// Main 0059BC50, 214 bytes. Keep the native frame and published words.
__declspec(naked) void __thiscall BackgroundStateUpdateView::write_objects_0059bc50(void*) {
    __asm {
        push ebx
        push ebp
        push esi
        push edi
        mov esi, ecx
        call create_background_track_005bf320
        mov ebx, dword ptr [esp + 014h]
        xor ebp, ebp
        cmp eax, ebp
        mov dword ptr [esi + 07h], eax
        je branch_0059bc92
        mov dword ptr [esp + 014h], eax
        lea eax, [esp + 014h]
        push eax
        mov ecx, ebx
        call nr::physics::rts_archive_transfer_persistent_10002000
        test eax, eax
        jne branch_0059bc92
        mov ecx, dword ptr [esi + 07h]
        push ecx
        call network::snapshot_release_jump_005cff12
        add esp, 04h
        mov dword ptr [esi + 07h], ebp
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 04h
    branch_0059bc92:
        call create_background_session_005bf440
        cmp eax, ebp
        mov dword ptr [esi + 0bh], eax
        je branch_0059bcc8
        lea edx, [esp + 014h]
        mov ecx, ebx
        push edx
        mov dword ptr [esp + 018h], eax
        call nr::physics::rts_archive_transfer_persistent_10002000
        test eax, eax
        jne branch_0059bcc8
        mov eax, dword ptr [esi + 0bh]
        push eax
        call network::snapshot_release_jump_005cff12
        add esp, 04h
        mov dword ptr [esi + 0bh], ebp
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 04h
    branch_0059bcc8:
        mov esi, offset background_persistent_flags_00accfcb
    branch_0059bccd:
        mov al, byte ptr [esi - 01h]
        test al, al
        je branch_0059bd00
        cmp byte ptr [esi], 00h
        je branch_0059bd00
        call create_background_car_005bef60
        mov edi, eax
        test edi, edi
        je branch_0059bd1f
        push ebp
        mov ecx, edi
        call BackgroundCarSnapshotView::copy_car_005bf0c0
        lea ecx, [esp + 014h]
        mov dword ptr [esp + 014h], edi
        push ecx
        mov ecx, ebx
        call nr::physics::rts_archive_transfer_persistent_10002000
        test eax, eax
        je branch_0059bd16
    branch_0059bd00:
        add esi, 02214h
        inc ebp
        cmp esi, offset background_persistent_flags_00accfcb + 0663c0h
        jl branch_0059bccd
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 04h
    branch_0059bd16:
        push edi
        call network::snapshot_release_jump_005cff12
        add esp, 04h
    branch_0059bd1f:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 04h
    }
}

}
