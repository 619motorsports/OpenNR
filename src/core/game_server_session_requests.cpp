#include "game_server_session_control.h"
#include "../network/socket_service.h"
#include "../network/session_contexts.h"

namespace nr2003::core {
using network::next_socket_context_005c2d60;
using network::next_state_context_005c2db0;
using network::context_mode_005c2d20;
using network::context_index_005c2e10;
using network::server_count_005f7cc0;

// Main 004F7ED0, 74 bytes. The iterator word sits immediately below the public return address.
__declspec(naked) std::uint32_t __cdecl server_contexts_idle_004f7ed0() {
    __asm {
        push ecx
        lea eax,[esp]
        mov dword ptr [esp],0
        push eax
        call next_socket_context_005c2d60
        add esp,4
        test al,al
        jz finish
    check_mode:
        mov ecx,[esp]
        push ecx
        call context_mode_005c2d20
        add esp,4
        cmp eax,1
        jne finish
        lea edx,[esp]
        push edx
        call next_socket_context_005c2d60
        add esp,4
        test al,al
        jnz check_mode
    finish:
        mov ecx,[esp]
        xor eax,eax
        test ecx,ecx
        sete al
        pop ecx
        ret
    }
}

// Main 00546750, 130 bytes. The phase word and each context word stay pending through iteration.
__declspec(naked) void __cdecl resume_server_clock_00546750() {
    __asm {
        push ecx
        push ebx
        push esi
        push edi
        call server_ticks_00509a60
        mov edi,eax
        call server_count_005f7cc0
        sub edi,eax
        mov esi,offset nr::physics::model_aux_records_00b32e20
        mov ebx,30h
    shift_next:
        push edi
        mov ecx,esi
        call ServerSessionAuxiliary::shift_ticks_005a0b20
        add esi,32ch
        dec ebx
        jnz shift_next
        push 2
        call set_server_phase_count_00544ea0
        lea eax,[esp+10h]
        mov dword ptr [esp+10h],0
        push eax
        call next_state_context_005c2db0
        add esp,8
        test al,al
        jz finish
        mov bl,1
    next_context:
        mov ecx,[esp+0ch]
        push ecx
        call context_index_005c2e10
        mov edx,eax
        shl edx,6
        sub edx,eax
        shl edx,2
        sub edx,eax
        lea eax,[esp+10h]
        push eax
        mov byte ptr [game_server_records_00be11a7+edx*4-187h],bl
        call next_state_context_005c2db0
        add esp,8
        test al,al
        jnz next_context
    finish:
        pop edi
        pop esi
        pop ebx
        pop ecx
        ret
    }
}
}
