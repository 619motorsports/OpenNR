#include "layout_radio_group.h"
#include "layout_text_methods.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(noinline) std::uint32_t __fastcall register_resource_event_body(volatile std::uint32_t* homes, std::uint32_t incoming) {
    struct Capture { void* resource; void* binding; void* node; }; volatile Capture saved;
    saved.resource = reinterpret_cast<void*>(homes[0]);
    if (!saved.resource) return incoming;
    saved.binding = reinterpret_cast<void*>(homes[1]);
    if (!saved.binding) return incoming;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<std::uint32_t*>(homes)), 24)) return 0;
    saved.node = reinterpret_cast<void*>(homes[0]);
    if (!saved.node) return 0;
    const auto key = field<std::uint32_t>(saved.binding, 4);
    field<std::uint32_t>(saved.node, 0x10) = 0;
    field<std::uint32_t>(saved.node, 0) = key;
    const auto mode = field<std::uint32_t>(saved.binding, 8);
    field<std::uint32_t>(saved.node, 0x14) = 0;
    field<std::uint32_t>(saved.node, 8) = mode;
    if (!mode) field<std::uint32_t>(saved.node, 0xC) = field<std::uint32_t>(saved.binding, 0xC);
    else field<std::uint32_t>(saved.node, 0xC) = field<std::uint32_t>(saved.binding, 0x10);
    const auto user = field<std::uint32_t>(saved.binding, 0x14);
    field<std::uint32_t>(saved.node, 4) = user;
    auto* root = field<void*>(saved.resource, 0x1A9);
    auto* result = insert_layout_event_0060e1f0(root, saved.node);
    field<void*>(saved.resource, 0x1A9) = result;
    return reinterpret_cast<std::uint32_t>(result);
}
}
// Main 0060E140..0060E1B6 retains incoming EAX and the actual public allocator output.
__declspec(naked) std::uint32_t __cdecl register_resource_event_0060e140(void*, const WindowDialogBinding*) {
    __asm {
        mov edx, eax
        lea ecx, [esp+4]
        call register_resource_event_body
        _emit 0xC3
    }
}

// Main 0060A0D0..0060A0E9 forwards the four native callback words.
__declspec(naked) std::uint32_t __cdecl radio_group_event_adapter_0060a0d0(void*, void*, void*, std::uint32_t) {
    __asm {
        mov edx, [esp+10h]
        mov ecx, [esp+0Ch]
        push edx
        mov edx, [esp+0Ch]
        mov eax, [ecx]
        push ecx
        push edx
        mov edx, [esp+10h]
        push edx
        call dword ptr [eax+78h]
        _emit 0xC3
    }
}

// Main 0060A5F0..0060A667 keeps the live sender word and pending identifier packet.
__declspec(naked) std::uint32_t __fastcall handle_radio_group_event_0060a5f0(void*, void*, void*, void*, void*, std::uint32_t) {
    __asm {
        push ecx
        push ebx
        push ebp
        push esi
        push edi
        mov edi, ecx
        xor esi, esi
        mov byte ptr [esp+13h], 1
        mov ebx, [edi+5ADh]
        test ebx, ebx
        jle event_done
        lea ebp, [edi+1ADh]
    next_child:
        mov ecx, [ebp]
        mov eax, [esp+1Ch]
        cmp ecx, eax
        jne enable_child
        mov [edi+9B5h], esi
        mov byte ptr [esp+13h], 0
        jmp child_done
    enable_child:
        call enable_dialog_action_0060b400
    child_done:
        inc esi
        add ebp, 4
        cmp esi, ebx
        jl next_child
        mov al, [esp+13h]
        test al, al
        jne event_done
        mov eax, [edi+9B5h]
        push ecx
        mov esi, esp
        mov ecx, [edi+eax*4+1ADh]
        call layout_control_identifier_00609ea0
        mov ecx, [edi+0Ah]
        push 0AAA3000h
        push edi
        mov [esi], eax
        mov edx, [ecx]
        call dword ptr [edx+40h]
    event_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 10h
    }
}

// Main 0060A670..0060A6C1 captures the requested index and count before callbacks.
__declspec(naked) std::uint32_t __fastcall select_radio_group_index_0060a670(void*, void*, std::int32_t) {
    __asm {
        push ebp
        mov ebp, [esp+8]
        push edi
        mov edi, ecx
        cmp ebp, [edi+9B5h]
        je selection_done
        test ebp, ebp
        jl selection_done
        mov eax, [edi+5ADh]
        cmp ebp, eax
        jge selection_done
        test eax, eax
        jle disable_selected
        push ebx
        push esi
        lea esi, [edi+1ADh]
        mov ebx, eax
    enable_next:
        mov ecx, [esi]
        call enable_dialog_action_0060b400
        add esi, 4
        dec ebx
        jne enable_next
        pop esi
        pop ebx
    disable_selected:
        mov ecx, [edi+ebp*4+1ADh]
        call disable_dialog_action_0060b320
        mov [edi+9B5h], ebp
    selection_done:
        pop edi
        pop ebp
        ret 4
    }
}
__declspec(naked) std::uint32_t __fastcall ignore_layout_group_event_0060a510(void*, void*, void*, void*, void*, std::uint32_t) {
    __asm { ret 10h }
}
__declspec(naked) std::uint32_t __fastcall unhandled_layout_group_event_005ff930(void*, void*, const std::uint32_t*) {
    __asm { mov eax, 0F00Eh }
    __asm { ret 4 }
}
__declspec(naked) std::uint32_t __fastcall enter_layout_group_005fd960(void*, void*) {
    __asm { mov byte ptr [ecx+8], 1 }
    __asm { _emit 0xC3 }
}
__declspec(naked) std::uint32_t __fastcall leave_layout_group_005fd970(void*, void*) {
    __asm { mov byte ptr [ecx+8], 0 }
    __asm { _emit 0xC3 }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
