#pragma runtime_checks("", off)
#include "background_snapshot_objects.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "network/session_result_archive.h"
#include "graphics/renderer_clone_methods.h"
#include "runtime/rts.h"
#include "menus/view_object_initialize.h"

namespace nr2003::core {
// Main 005BF320, 49 bytes. The allocator publishes into native S-4.
__declspec(naked) void* __cdecl create_background_track_005bf320() {
    __asm {
        push ecx
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push 115h
        push eax
        call nr2003::menus::mem_allocate_005cfce4
        add esp,8
        test eax,eax
        jz failed
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 000h
        test ecx,ecx
        jz failed
        call construct_weekend_descriptor_005bf3a0
        test eax,eax
        jz finished
        inc dword ptr [eax+4]
    finished:
        pop ecx
        ret
    failed:
        xor eax,eax
        pop ecx
        ret
    }
}
// Main 005BF440, 46 bytes. The allocator publishes into native S-4.
__declspec(naked) void* __cdecl create_background_session_005bf440() {
    __asm {
        push ecx
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push 14h
        push eax
        call nr2003::menus::mem_allocate_005cfce4
        add esp,8
        test eax,eax
        jz failed
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 000h
        test ecx,ecx
        jz failed
        call construct_session_descriptor_005bf4b0
        test eax,eax
        jz finished
        inc dword ptr [eax+4]
    finished:
        pop ecx
        ret
    failed:
        xor eax,eax
        pop ecx
        ret
    }
}
// Main 005BF3F0, 76 bytes. Publish the pending object after acquiring the service.
__declspec(naked) std::uint32_t __fastcall archive_weekend_descriptor_005bf3f0(void*,void*,void*) {
    __asm {
        push esi
        mov esi,ecx
        mov ecx,[esp+8]
        push 0adh
        lea eax,[esi+8]
        push eax
        call nr2003::network::SnapshotArchiveView::transfer_bytes_005cff5a
        test eax,eax
        jz failed
        push esi
        call acquire_background_state_service_0059b7a0
        mov ecx,eax
        call publish_weekend_descriptor_0059bd30
        mov eax,1
        pop esi
        ret 4
    failed:
        push 0
        call acquire_background_state_service_0059b7a0
        mov ecx,eax
        call publish_weekend_descriptor_0059bd30
        push esi
        call nr2003::network::snapshot_release_jump_005cff12
        add esp,4
        xor eax,eax
        pop esi
        ret 4
    }
}
// Main 005BF570, 105 bytes. Failure releases before publishing null.
__declspec(naked) std::uint32_t __fastcall archive_session_descriptor_005bf570(void*,void*,void*) {
    __asm {
        push ebx
        push esi
        mov esi,ecx
        push edi
        mov edi,[esp+10h]
        push 4
        lea eax,[esi+8]
        mov ecx,edi
        push eax
        mov ebx,1
        call nr2003::network::SnapshotArchiveView::transfer_bytes_005cff5a
        test eax,eax
        jz failed
        lea ecx,[esi+0ch]
        push 4
        push ecx
        mov ecx,edi
        call nr2003::network::SnapshotArchiveView::transfer_bytes_005cff5a
        test eax,eax
        jz failed
        lea edx,[esi+10h]
        push 4
        push edx
        mov ecx,edi
        call nr2003::network::SnapshotArchiveView::transfer_bytes_005cff5a
        test eax,eax
        jnz captured
    failed:
        xor ebx,ebx
    captured:
        test ebx,ebx
        mov eax,esi
        jnz publish
        push esi
        call nr2003::network::snapshot_release_jump_005cff12
        add esp,4
        xor eax,eax
    publish:
        push eax
        call acquire_background_state_service_0059b7a0
        mov ecx,eax
        call publish_session_descriptor_0059bd40
        pop edi
        mov eax,ebx
        pop esi
        pop ebx
        ret 4
    }
}
// Main 005C13C0, 32 bytes. Capture the flag before replacing the table.
__declspec(naked) void* __fastcall delete_weekend_descriptor_005c13c0(void*,void*,std::uint32_t) {
    __asm {
        mov al,[esp+4]
        push esi
        mov esi,ecx
        test al,1
        mov dword ptr [esi],offset nr2003::menus::persistent_object_table_006e97e4
        jz finished
        push esi
        call memory_free_005cfccc
        add esp,4
    finished:
        mov eax,esi
        pop esi
        ret 4
    }
}
// Main 005C13F0, 32 bytes. Keep this distinct native entry.
__declspec(naked) void* __fastcall delete_session_descriptor_005c13f0(void*,void*,std::uint32_t) {
    __asm {
        mov al,[esp+4]
        push esi
        mov esi,ecx
        test al,1
        mov dword ptr [esi],offset nr2003::menus::persistent_object_table_006e97e4
        jz finished
        push esi
        call memory_free_005cfccc
        add esp,4
    finished:
        mov eax,esi
        pop esi
        ret 4
    }
}
}
