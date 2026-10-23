#pragma runtime_checks("", off)
#include "svcar_descriptor.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "game_server_session_initialize.h"
#include "game_server_session_shutdown.h"
#include "network/context_protocol.h"
#include "network/context_protected_values.h"
#include "network/session_result_archive.h"
#include "menus/view_object_initialize.h"
#include "graphics/renderer_clone_methods.h"

namespace nr2003::core {
// Main 005BEF60, 49 bytes. Preserve the native published words.
__declspec(naked) void* __cdecl create_background_car_005bef60() {
    __asm {
        push	ecx
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push	0221dh
        push	eax
        call menus::mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_005bef8d
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 000h
        test	ecx, ecx
        je loc_005bef8d
        call construct_svcar_descriptor_005befe0
        test	eax, eax
        je loc_005bef8b
        inc	dword ptr [eax + 04h]
    loc_005bef8b:
        pop	ecx
        ret
    loc_005bef8d:
        xor	eax, eax
        pop	ecx
        ret
    }
}
// Main 005BEFE0, 211 bytes. Preserve the native published words.
__declspec(naked) void* __fastcall construct_svcar_descriptor_005befe0(void*) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        xor	ebx, ebx
        lea	edi, [esi + 04b8h]
        mov	dword ptr [esi + 04h], ebx
        mov	dword ptr [esi], offset menus::persistent_object_table_006e97e4
        mov	ecx, edi
        mov	dword ptr [esi + 010h], ebx
        mov	dword ptr [esi + 0ch], ebx
        call network::initialize_protected_storage_004f67d0
        mov	ecx, offset network::protected_pool_00f6eafc
        call network::allocate_protected_cell_004f6900
        mov	ecx, offset network::protected_pool_00f6eafc
        mov	dword ptr [edi + 08h], eax
        call network::allocate_protected_cell_004f6900
        mov	ecx, offset network::protected_pool_00f6eafc
        mov	dword ptr [edi], eax
        call network::allocate_protected_cell_004f6900
        mov	dword ptr [edi + 04h], eax
        mov	eax, dword ptr [edi + 08h]
        push	04h
        push	eax
        mov	ecx, edi
        call network::refill_key_004f68c0
        mov	ecx, dword ptr [edi + 08h]
        mov	edx, dword ptr [edi]
        push	04h
        push	offset network::protected_mask_00f72118
        mov	eax, dword ptr [ecx]
        mov	dword ptr [edx], eax
        mov	ecx, dword ptr [edi]
        mov	edx, dword ptr [edi + 04h]
        push	ecx
        push	edx
        mov	ecx, edi
        call network::xor_bytes_00425e80
        add	edi, 0ch
        push	020h
        push	edi
        call network::initialize_protected_lock_005f5870
        add	esp, 08h
        lea	ecx, [esi + 04e8h]
        call initialize_session_float_record_004f6320
        lea	ecx, [esi + 0520h]
        call construct_protected_double_record_004f6560
        lea	edx, [esi + 01323h]
        or	eax, -01h
        mov	ecx, edx
        lea	edi, [edx + 0ch]
        mov	dword ptr [ecx], eax
        mov	dword ptr [ecx + 04h], eax
        mov	ecx, 01ah
        xor	eax, eax
        rep stosd
        mov	dword ptr [esi + 08h], offset svcar_embedded_table_006f3dc4
        mov	byte ptr [esi + 0221ch], bl
        mov	dword ptr [esi], offset svcar_descriptor_table_006f766c
        mov	dword ptr [esi + 01a7eh], ebx
        mov	eax, esi
        pop	edi
        pop	esi
        pop	ebx
        ret
    }
}
// Main 005BF290, 138 bytes. Preserve the native published words.
__declspec(naked) std::uint32_t __fastcall archive_svcar_descriptor_005bf290(void*,void*,void*) {
    __asm {
        push	ebx
        mov	ebx, ecx
        push	ebp
        push	esi
        mov	esi, dword ptr [ebx + 01a7eh]
        xor	ebp, ebp
        cmp	esi, ebp
        je loc_005bf2b0
        push	edi
        lea	edi, [ebx + 019e6h]
        mov	ecx, 026h
        rep movsd
        pop	edi
    loc_005bf2b0:
        mov	esi, dword ptr [esp + 010h]
        lea	eax, [ebx + 08h]
        push	02214h
        push	eax
        mov	ecx, esi
        mov	dword ptr [ebx + 0ch], ebp
        mov	dword ptr [ebx + 010h], ebp
        call network::SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        je loc_005bf312
        lea	ecx, [ebx + 0221ch]
        push	01h
        push	ecx
        mov	ecx, esi
        call network::SnapshotArchiveView::transfer_bytes_005cff5a
        test	eax, eax
        je loc_005bf312
        lea	edx, [ebx + 019e6h]
        push	ebx
        mov	esi, 01h
        mov	dword ptr [ebx + 01a7eh], edx
        call acquire_background_state_service_0059b7a0
        mov	ecx, eax
        call publish_svcar_descriptor_0059bd70
        test	eax, eax
        jne loc_005bf30a
        pop	esi
        pop	ebp
        pop	ebx
        ret	04h
    loc_005bf30a:
        mov	eax, esi
        pop	esi
        pop	ebp
        pop	ebx
        ret	04h
    loc_005bf312:
        mov	eax, ebp
        pop	esi
        pop	ebp
        pop	ebx
        ret	04h
    }
}
// Main 005C1330, 120 bytes. Preserve the native published words.
__declspec(naked) void* __fastcall delete_svcar_descriptor_005c1330(void*,void*,std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	ecx, offset network::protected_double_pool_00f6f108
        mov	eax, dword ptr [esi + 0528h]
        push	eax
        call return_background_double_cell_0040c120
        mov	ecx, dword ptr [esi + 0520h]
        push	ecx
        mov	ecx, offset network::protected_double_pool_00f6f108
        call return_background_double_cell_0040c120
        mov	edx, dword ptr [esi + 0524h]
        mov	ecx, offset network::protected_double_pool_00f6f108
        push	edx
        call return_background_double_cell_0040c120
        lea	eax, [esi + 052ch]
        push	eax
        call network::destroy_protected_lock_005f5880
        add	esp, 04h
        lea	ecx, [esi + 04e8h]
        call destroy_session_float_record_0054f880
        lea	ecx, [esi + 04b8h]
        call destroy_session_float_record_0054f880
        mov	al, byte ptr [esp + 08h]
        mov	dword ptr [esi], offset menus::persistent_object_table_006e97e4
        test	al, 01h
        je loc_005c13a2
        push	esi
        call memory_free_005cfccc
        add	esp, 04h
    loc_005c13a2:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
// Main 0059BD70, 97 bytes. Preserve the native published words.
__declspec(naked) std::uint32_t __fastcall publish_svcar_descriptor_0059bd70(void*,void*,void*) {
    __asm {
        push	ecx
        push	esi
        mov	esi, ecx
        xor	edx, edx
        push	edi
        mov	eax, dword ptr [esi + 01bh]
        lea	ecx, [esi + 0fh]
        test	eax, eax
        je loc_0059bda1
        mov	edi, dword ptr [esp + 010h]
    loc_0059bd85:
        cmp	dword ptr [eax + 010h], edi
        jae loc_0059bd8f
        mov	eax, dword ptr [eax + 0ch]
        jmp loc_0059bd94
    loc_0059bd8f:
        mov	edx, eax
        mov	eax, dword ptr [eax + 08h]
    loc_0059bd94:
        test	eax, eax
        jne loc_0059bd85
        test	edx, edx
        je loc_0059bda1
        cmp	edi, dword ptr [edx + 010h]
        jae loc_0059bda4
    loc_0059bda1:
        lea	edx, [ecx + 04h]
    loc_0059bda4:
        add	esi, 013h
        cmp	edx, esi
        jne loc_0059bdc6
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 010h
        lea	edx, [esp + 08h]
        push	eax
        push	edx
        call insert_background_car_tree_0059cf40
        cmp	dword ptr [eax], esi
        jne loc_0059bdc6
        pop	edi
        xor	eax, eax
        pop	esi
        pop	ecx
        ret	04h
    loc_0059bdc6:
        pop	edi
        mov	eax, 01h
        pop	esi
        pop	ecx
        ret	04h
    }
}
}
