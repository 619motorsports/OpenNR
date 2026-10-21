#include "layout_bitmap_observer.h"
#include "view_event_graph.h"

namespace nr2003::menus {
// Native pending words and tail returns expose the original public-call contract.
__declspec(naked) std::uint32_t __fastcall register_layout_allocation_00609e60(void*, void*) {
    __asm {
        push ecx
        mov ecx, [ecx+0Ah]
        call register_cached_view_allocation_005fc510
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall register_cached_view_allocation_005fc510(void*, void*, void*) {
    __asm {
        mov eax, [esp+4]
        push eax
        push ecx
        call register_view_allocation_0060eac0
        add esp, 8
        ret 4
    }
}
__declspec(naked) std::uint32_t __cdecl register_view_allocation_0060eac0(void*, std::uint32_t) {
    __asm {
        call get_view_manager_0060ebc0
        test eax, eax
        je no_manager
        mov eax, [esp+8]
        mov ecx, [esp+4]
        push eax
        push ecx
        call get_view_manager_0060ebc0
        mov ecx, eax
        call add_view_allocation_event_0060f540
    no_manager:
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __cdecl route_view_value_0060e960(std::uint32_t) {
    __asm {
        call get_view_manager_0060ebc0
        test eax, eax
        je no_manager
        mov eax, [esp+4]
        push eax
        call get_view_manager_0060ebc0
        mov ecx, eax
        call view_noop_0060eef0
    no_manager:
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __cdecl current_view_value_0060e980() {
    __asm {
        call get_view_manager_0060ebc0
        test eax, eax
        jne has_manager
        _emit 0xC3
    has_manager:
        call get_view_manager_0060ebc0
        mov ecx, eax
        jmp view_value_0060ef00
    }
}
}
