#include "rts_program_profile_startup.h"
#include "../physics/rts_profile_native_error.h"

namespace nr::physics {
using namespace nr2003::network;
// RTS 1000D800, 10 bytes. The second entry is a native tail call.
__declspec(noinline) void __cdecl rts_initializer_1000d800() {
    rts_construct_program_profile_1000d810();
    rts_register_program_profile_exit_1000d820();
}
}
namespace nr2003::network {
// RTS 1000D810, 10 bytes.
void __cdecl rts_construct_program_profile_1000d810() {
    rts_program_profile_construct_1000d880(rts_runtime_program_profile_10046fe0, nullptr);
}
// RTS 1000D820, 12 bytes.
void __cdecl rts_register_program_profile_exit_1000d820() {
    nr::physics::rts_register_exit_100167b9(rts_destroy_program_profile_global_1000d830);
}
// RTS 1000D830, 10 bytes.
void __cdecl rts_destroy_program_profile_global_1000d830() {
    rts_program_profile_destroy_1000d8e0(rts_runtime_program_profile_10046fe0, nullptr);
}
}
