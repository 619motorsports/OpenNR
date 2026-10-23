#include "background_state_acquire.h"
#include "menus/view_object_initialize.h"
namespace nr2003::core {
// The allocator receives the original return-adjacent output word.
// Main 0059B690.
__declspec(naked) BackgroundStateServicePrefix* __thiscall BackgroundStateAcquireView::initialize_0059b690() {
    __asm {
        mov	eax, ecx
        xor	ecx, ecx
        lea	edx, [eax + 013h]
        mov	byte ptr [eax], cl
        mov	byte ptr [eax + 01h], cl
        mov	byte ptr [eax + 02h], cl
        mov	dword ptr [eax + 03h], ecx
        mov	dword ptr [eax + 07h], ecx
        mov	dword ptr [eax + 0bh], ecx
        mov	dword ptr [eax + 0fh], ecx
        mov	dword ptr [edx], ecx
        mov	dword ptr [edx + 04h], ecx
        mov	dword ptr [edx + 08h], ecx
        mov	dword ptr [edx + 0ch], ecx
        mov	dword ptr [eax + 017h], edx
        lea	edx, [eax + 027h]
        mov	dword ptr [eax + 023h], ecx
        mov	dword ptr [edx], ecx
        mov	dword ptr [edx + 04h], ecx
        mov	dword ptr [edx + 08h], ecx
        mov	dword ptr [edx + 0ch], ecx
        mov	dword ptr [eax + 02bh], edx
        ret
    }
}

// Main 0059B7A0.
__declspec(naked) BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b7a0() {
    __asm {
        push	ecx
        mov	eax, dword ptr [background_state_service_00daceb0]
        test	eax, eax
        jne branch_0059b7d8
        // LEA EAX,[ESP] retains the native displacement byte.
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push	03fh
        push	eax
        call menus::mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je branch_0059b7d1
        // MOV ECX,[ESP] retains the native displacement byte.
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 000h
        test	ecx, ecx
        je branch_0059b7d1
        call BackgroundStateAcquireView::initialize_0059b690
        mov	dword ptr [background_state_service_00daceb0], eax
        pop	ecx
        ret
    branch_0059b7d1:
        xor	eax, eax
        mov	dword ptr [background_state_service_00daceb0], eax
    branch_0059b7d8:
        pop	ecx
        ret
    }
}

// Main 0059BD50.
__declspec(naked) void __thiscall BackgroundStateAcquireView::set_snapshot_0059bd50(void*) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [ecx + 037h], eax
        ret	04h
    }
}

}
