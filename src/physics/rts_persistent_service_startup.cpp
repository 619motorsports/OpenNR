#include "rts_persistent_service_startup.h"

namespace nr::physics {

// RTS 10002450: 46 bytes. Both exit registrations are unconditional.
__declspec(naked) void __cdecl rts_initializer_10002450() {
    __asm {
        mov al, byte ptr [rts_persistent_registration_guard_10058f96]
        push ebx
        mov bl, 1h
        // test bl, al; retain the native register encoding.
        _emit 084h
        _emit 0c3h
        jne branch_2463
        or al, bl
        mov byte ptr [rts_persistent_registration_guard_10058f96], al
    branch_2463:
        call rts_register_persistent_exit_10002480
        mov al, byte ptr [rts_persistent_registration_guard_10058f97]
        // test bl, al; retain the native register encoding.
        _emit 084h
        _emit 0c3h
        jne branch_2478
        or al, bl
        mov byte ptr [rts_persistent_registration_guard_10058f97], al
    branch_2478:
        pop ebx
        jmp rts_register_persistent_exit_10002490
    }
}

// RTS 10002480: 12 bytes. Retain the first original callback packet.
__declspec(naked) void __cdecl rts_register_persistent_exit_10002480() {
    __asm {
        push offset rts_persistent_exit_10002c80
        call rts_register_exit_100167b9
        pop ecx
        ret
    }
}

// RTS 10002490: 12 bytes. Retain the second original callback packet.
__declspec(naked) void __cdecl rts_register_persistent_exit_10002490() {
    __asm {
        push offset rts_persistent_exit_10002c70
        call rts_register_exit_100167b9
        pop ecx
        ret
    }
}

// RTS 10002C70: 1 byte. Complete native RET callback.
__declspec(naked) void __cdecl rts_persistent_exit_10002c70() {
    __asm {
        _emit 0c3h
    }
}

// RTS 10002C80: 1 byte. Complete native RET callback.
__declspec(naked) void __cdecl rts_persistent_exit_10002c80() {
    __asm {
        _emit 0c3h
    }
}
}
