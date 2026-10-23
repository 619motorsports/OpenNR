#include "rts_program_profile_startup.h"
#include "../physics/rts_profile_native_error.h"

namespace nr::physics {
using namespace nr2003::network;
// RTS 1000D800, 10 bytes. The second entry is a native tail call.
__declspec(naked) void __cdecl rts_initializer_1000d800() {
    __asm {
        call rts_construct_program_profile_1000d810
        jmp rts_register_program_profile_exit_1000d820
    }
}
}
namespace nr2003::network {
// RTS 1000D810, 10 bytes.
__declspec(naked) void __cdecl rts_construct_program_profile_1000d810() {
    __asm {
        mov ecx,offset rts_runtime_program_profile_10046fe0
        jmp rts_program_profile_construct_1000d880
    }
}
// RTS 1000D820, 12 bytes. Preserve the full registration status.
__declspec(naked) void __cdecl rts_register_program_profile_exit_1000d820() {
    __asm {
        push offset rts_destroy_program_profile_global_1000d830
        call nr::physics::rts_register_exit_100167b9
        pop ecx
        ret
    }
}
// RTS 1000D830, 10 bytes.
__declspec(naked) void __cdecl rts_destroy_program_profile_global_1000d830() {
    __asm {
        mov ecx,offset rts_runtime_program_profile_10046fe0
        jmp rts_program_profile_destroy_1000d8e0
    }
}
}
