#include "session_result_archive.h"
#include "core/background_state_acquire.h"
#include "graphics/renderer_clone_methods.h"
#include "menus/view_tables.h"
namespace nr2003::network {
// Keep the pending object word through acquire and the consuming setter.
// Main 005BFCA0.
__declspec(naked) std::uint32_t __thiscall SessionResultSnapshot::transfer_005bfca0(Archive*) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esp + 010h]
        push	029456h
        lea	eax, [esi + 08h]
        mov	ecx, edi
        push	eax
        mov	ebx, 01h
        call SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        je branch_005bfd1e
        lea	ecx, [esi + 02945eh]
        push	016538h
        push	ecx
        mov	ecx, edi
        call SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        je branch_005bfd1e
        lea	edx, [esi + 03f996h]
        push	010c0h
        push	edx
        mov	ecx, edi
        call SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        je branch_005bfd1e
        lea	eax, [esi + 040a56h]
        push	03f50h
        push	eax
        mov	ecx, edi
        call SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        je branch_005bfd1e
        lea	ecx, [esi + 0449a6h]
        push	03b36h
        push	ecx
        mov	ecx, edi
        call SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        jne branch_005bfd20
    branch_005bfd1e:
        xor	ebx, ebx
    branch_005bfd20:
        test	ebx, ebx
        mov	eax, esi
        jne branch_005bfd31
        push	esi
        call snapshot_release_jump_005cff12
        add	esp, 04h
        xor	eax, eax
    branch_005bfd31:
        push	eax
        call core::acquire_background_state_service_0059b7a0
        mov	ecx, eax
        call core::BackgroundStateAcquireView::set_snapshot_0059bd50
        pop	edi
        mov	eax, ebx
        pop	esi
        pop	ebx
        ret	04h
    }
}

// Main 005C1490.
__declspec(naked) const char* __thiscall SessionResultSnapshot::class_name_005c1490() {
    __asm {
        mov	eax, offset snapshot_class_name_00752ff4
        ret
    }
}

// Main 005C14A0.
__declspec(naked) void* __thiscall SessionResultSnapshot::delete_005c14a0(std::uint32_t) {
    __asm {
        mov	al, byte ptr [esp + 04h]
        push	esi
        mov	esi, ecx
        test	al, 01h
        mov	dword ptr [esi], offset menus::persistent_object_table_006e97e4
        je branch_005c14ba
        push	esi
        call menus::mem_free_005cfccc
        add	esp, 04h
    branch_005c14ba:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}

}
