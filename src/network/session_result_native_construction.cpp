#include "session_result_native_construction.h"
#include "session_results_table.h"
#include "recording_playback_reset.h"
#include "core/game_server_session_transition.h"
#include "core/short_model_reset.h"
#include "physics/model_wear.h"
#include "graphics/renderer_clone_methods.h"
namespace nr2003::network {
// Keep ordered constructor writes, aligned public frame and forward overlap copies.
// Main 005433C0.
__declspec(naked) RecordedGridView* __thiscall RecordedGridView::initialize_005433c0(void*,void*,void*,std::int32_t,std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [esp + 08h]
        mov	dword ptr [ecx + 0ch], eax
        mov	eax, dword ptr [esp + 0ch]
        mov	dword ptr [ecx + 014h], eax
        mov	eax, dword ptr [esp + 014h]
        push	esi
        mov	dword ptr [ecx + 010h], edx
        mov	edx, dword ptr [esp + 014h]
        xor	esi, esi
        cmp	eax, 01h
        mov	dword ptr [ecx], edx
        mov	dword ptr [ecx + 04h], eax
        mov	dword ptr [ecx + 08h], esi
        jle branch_005433fb
    branch_005433ed:
        cdq
        sub	eax, edx
        inc	esi
        sar eax, 1
        cmp	eax, 01h
        jg branch_005433ed
        mov	dword ptr [ecx + 08h], esi
    branch_005433fb:
        mov	eax, ecx
        pop	esi
        ret	014h
    }
}

// Main 005BF660.
__declspec(naked) void* __thiscall SessionResultSnapshot::construct_005bf660() {
    __asm {
        push	esi
        mov	esi, ecx
        xor	eax, eax
        push	0200h
        lea	ecx, [esi + 01033ah]
        mov	dword ptr [esi + 04h], eax
        mov	dword ptr [esi], offset menus::persistent_object_table_006e97e4
        mov	byte ptr [esi + 0128eh], al
        lea	eax, [ecx + 018344h]
        push	030h
        push	eax
        lea	edx, [ecx + 018044h]
        lea	eax, [ecx + 044h]
        push	edx
        push	eax
        mov	dword ptr [esi + 08h], offset session_result_base_table_006ecc20
        call RecordedGridView::initialize_005433c0
        mov	dword ptr [esi + 08h], offset session_result_concrete_table_006f77b8
        mov	dword ptr [esi + 02945eh], offset session_interface_table_006f7780
        mov	dword ptr [esi + 03f996h], offset simulation_base_table_006f7750
        lea	eax, [esi + 03fdc6h]
        mov	edx, 030h
        mov	ecx, offset value_table_006eccf0
    branch_005bf6ca:
        mov	dword ptr [eax], ecx
        add	eax, 0ch
        dec	edx
        jne branch_005bf6ca
        lea	eax, [esi + 040006h]
        mov	edx, 030h
    branch_005bf6dd:
        mov	dword ptr [eax], ecx
        add	eax, 0ch
        dec	edx
        jne branch_005bf6dd
        mov	dword ptr [esi + 03f996h], offset simulation_table_006f7710
        mov	dword ptr [esi + 040a56h], offset race_base_table_006f76e0
        lea	eax, [esi + 040a7bh]
        mov	edx, 0ch
    branch_005bf704:
        mov	dword ptr [eax], ecx
        add	eax, 0ch
        dec	edx
        jne branch_005bf704
        mov	dword ptr [esi + 040b13h], ecx
        mov	dword ptr [esi + 040a56h], offset race_table_006f76a0
        lea	eax, [esi + 0449a6h]
        mov	edx, 01ah
    branch_005bf727:
        mov	dword ptr [eax + 036h], ecx
        mov	dword ptr [eax + 042h], ecx
        mov	dword ptr [eax + 04eh], ecx
        mov	dword ptr [eax + 05ah], ecx
        mov	dword ptr [eax], offset named_table_006ecd38
        add	eax, 0247h
        dec	edx
        jne branch_005bf727
        mov	ecx, esi
        mov	dword ptr [esi], offset snapshot_table_006f7690
        call SessionResultSnapshot::capture_005bf760
        mov	eax, esi
        pop	esi
        ret
    }
}

// Main 005BF760.
__declspec(naked) void __thiscall SessionResultSnapshot::capture_005bf760() {
    __asm {
        push	ebp
        mov	ebp, esp
        and	esp, -08h
        sub	esp, 08h
        push	ebx
        push	ebp
        push	esi
        mov	ebx, ecx
        push	edi
        mov	dword ptr [esp + 014h], ebx
        call nr::physics::model_interface_00538ab0
        mov	ebp, eax
        add	ebx, 08h
        push	ebp
        mov	ecx, ebx
        call SessionInterfaceCopy::model_005c1aa0
        lea	eax, [ebp + 010328h]
        lea	ecx, [ebx + 010328h]
        lea	esi, [ebp + 010332h]
        lea	edi, [ebx + 010332h]
        mov	edx, dword ptr [eax]
        mov	dword ptr [ecx], edx
        mov	edx, dword ptr [eax + 04h]
        mov	dword ptr [ecx + 04h], edx
        mov	edx, 030h
        mov	ax, word ptr [eax + 08h]
        mov	word ptr [ecx + 08h], ax
        mov	ecx, 062d1h
        rep movsd
        mov	eax, ebp
        lea	ecx, [ebx + 028e76h]
        sub	eax, ebx
    branch_005bf7c5:
        mov	esi, dword ptr [eax + ecx]
        mov	dword ptr [ecx], esi
        add	ecx, 04h
        dec	edx
        jne branch_005bf7c5
        lea	ecx, [ebx + 028f36h]
        mov	edx, 064h
    branch_005bf7db:
        mov	esi, dword ptr [ecx + eax]
        mov	dword ptr [ecx], esi
        add	ecx, 04h
        dec	edx
        jne branch_005bf7db
        mov	edi, 0fffd6f3ah
        lea	esi, [ebx + 0290c6h]
        sub	edi, ebx
    branch_005bf7f3:
        mov	cl, byte ptr [esi + eax]
        mov	byte ptr [esi], cl
        inc	esi
        lea	edx, [edi + esi]
        cmp	edx, 030h
        jb branch_005bf7f3
        lea	ecx, [ebx + 0290f6h]
        mov	edx, 030h
    branch_005bf80c:
        mov	esi, dword ptr [ecx + eax]
        mov	dword ptr [ecx], esi
        mov	esi, dword ptr [ecx + eax + 04h]
        mov	dword ptr [ecx + 04h], esi
        add	ecx, 08h
        dec	edx
        jne branch_005bf80c
        mov	edi, 0fffd6d8ah
        lea	esi, [ebx + 029276h]
        sub	edi, ebx
    branch_005bf82b:
        mov	cl, byte ptr [esi + eax]
        mov	byte ptr [esi], cl
        inc	esi
        lea	edx, [edi + esi]
        cmp	edx, 01b0h
        jb branch_005bf82b
        mov	esi, 0fffd6bdah
        lea	ecx, [ebx + 029426h]
        sub	esi, ebx
    branch_005bf849:
        mov	dl, byte ptr [ecx + eax]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [esi + ecx]
        cmp	edx, 030h
        jb branch_005bf849
        call core::server_session_interface_00538ac0
        mov	ebp, dword ptr [esp + 014h]
        mov	edi, eax
        push	edi
        lea	esi, [ebp + 02945eh]
        mov	ecx, esi
        call SessionInterfaceCopy::session_005c1bc0
        mov	eax, dword ptr [edi + 028h]
        mov	dword ptr [esi + 028h], eax
        mov	ecx, dword ptr [edi + 02ch]
        mov	dword ptr [esi + 02ch], ecx
        mov	edx, dword ptr [edi + 030h]
        mov	dword ptr [esi + 030h], edx
        mov	eax, dword ptr [edi + 034h]
        mov	dword ptr [esi + 034h], eax
        mov	eax, edi
        lea	ecx, [esi + 038h]
        sub	eax, esi
        mov	edx, 030h
    branch_005bf894:
        mov	edi, dword ptr [eax + ecx]
        mov	dword ptr [ecx], edi
        mov	edi, dword ptr [eax + ecx + 04h]
        mov	dword ptr [ecx + 04h], edi
        add	ecx, 08h
        dec	edx
        jne branch_005bf894
        lea	ecx, [esi + 01b8h]
        mov	edx, 030h
    branch_005bf8b1:
        mov	edi, dword ptr [eax + ecx]
        mov	dword ptr [ecx], edi
        add	ecx, 04h
        dec	edx
        jne branch_005bf8b1
        mov	edi, 0fffffd88h
        lea	ecx, [esi + 0278h]
        sub	edi, esi
    branch_005bf8c9:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf8c9
        mov	edi, 0fffffd58h
        lea	ecx, [esi + 02a8h]
        sub	edi, esi
    branch_005bf8e4:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf8e4
        mov	edi, 0fffffd28h
        lea	ecx, [esi + 02d8h]
        sub	edi, esi
    branch_005bf8ff:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf8ff
        mov	edi, 0fffffcf8h
        lea	ecx, [esi + 0308h]
        sub	edi, esi
    branch_005bf91a:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf91a
        mov	edi, 0fffffcc8h
        lea	ecx, [esi + 0338h]
        sub	edi, esi
    branch_005bf935:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf935
        mov	edi, 0fffffc98h
        lea	ecx, [esi + 0368h]
        sub	edi, esi
    branch_005bf950:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf950
        mov	edi, 0fffffc68h
        lea	ecx, [esi + 0398h]
        sub	edi, esi
    branch_005bf96b:
        mov	dl, byte ptr [eax + ecx]
        mov	byte ptr [ecx], dl
        inc	ecx
        lea	edx, [edi + ecx]
        cmp	edx, 030h
        jb branch_005bf96b
        lea	ecx, [esi + 03c8h]
        mov	edx, 030h
    branch_005bf984:
        mov	edi, dword ptr [eax + ecx]
        mov	dword ptr [ecx], edi
        add	ecx, 04h
        dec	edx
        jne branch_005bf984
        lea	edx, [esi + 0488h]
        mov	ebx, 02ch
    branch_005bf99a:
        lea	esi, [eax + edx]
        mov	edi, edx
        mov	ecx, 0201h
        add	edx, 0804h
        dec	ebx
        rep movsd
        jne branch_005bf99a
        call core::server_simulation_interface_00538ad0
        push	eax
        lea	ecx, [ebp + 03f996h]
        call SessionInterfaceCopy::simulation_005c14c0
        call nr::physics::race_interface_00538ae0
        push	eax
        lea	ecx, [ebp + 040a56h]
        call SessionInterfaceCopy::race_005c16d0
        xor	esi, esi
        lea	edi, [ebp + 0449a6h]
    branch_005bf9d9:
        push	esi
        call core::server_named_interface_00538af0
        add	esp, 04h
        mov	ecx, edi
        push	eax
        call SessionInterfaceCopy::named_005c19c0
        inc	esi
        add	edi, 0247h
        cmp	esi, 01ah
        jl branch_005bf9d9
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        mov	esp, ebp
        pop	ebp
        ret
    }
}

}

