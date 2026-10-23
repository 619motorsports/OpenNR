#include "layout_file_list_interface.h"
#include "layout_multiline_events.h"
#include "layout_bitmap_observer.h"
namespace nr2003::menus {
// Public argument homes and partial register returns require these native boundaries.
__declspec(naked) std::uint32_t __fastcall bind_file_list_view_00606070(void*, void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 0ch]
        mov	esi, ecx
        push	edi
        call bind_layout_event_view_00609d10
        mov	ecx, esi
        call register_layout_allocation_00609e60
        mov	eax, dword ptr [esi + 01b7h]
        push	0ah
        mov	esi, dword ptr [eax]
        mov	ecx, esi
        mov	edx, dword ptr [esi]
        call	dword ptr [edx + 0ch]
        mov	dword ptr [esi + 0bfh], edi
        pop	edi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall set_file_list_first_row_00606920(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 01b7h]
        mov	edx, dword ptr [esp + 04h]
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [ecx]
        mov	dword ptr [ecx + 05fh], edx
        call	dword ptr [eax + 08h]
        ret	04h
    }
}
std::uint32_t __fastcall get_file_list_first_row_00606960(void* control, void*) {
    auto* cell = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(control) + 0x1B7);
    auto* row = *static_cast<void* volatile*>(cell);
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(row) + 0x5F);
}
__declspec(naked) std::uint32_t* __fastcall get_file_list_row_range_00606970(void*, void*, std::uint32_t*) {
    __asm {
        mov	eax, dword ptr [ecx + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [ecx + 06fh]
        mov	edx, dword ptr [ecx + 063h]
        sub	eax, edx
        xor	ecx, ecx
        test	eax, eax
        setle	cl
        dec	ecx
        and	ecx, eax
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], 00h
        mov	dword ptr [eax + 04h], ecx
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall get_file_list_state_006072f0(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 01d3h]
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall mark_file_list_link_00607300(void*, void*) {
    __asm {
        mov	byte ptr [ecx + 025h], 01h
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall file_list_unused_00606950(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall reject_file_list_action_00605f70(void*, void*, std::uint32_t) {
    __asm {
        xor	al, al
        ret	04h
    }
}
}
